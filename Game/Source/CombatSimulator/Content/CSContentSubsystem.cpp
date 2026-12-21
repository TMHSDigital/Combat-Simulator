#include "CSContentSubsystem.h"

#include "../CombatSimulator.h"
#include "CSStrikeMoveDefinition.h"
#include "../Opponent/CSOpponentStyle.h"
#include "CSArenaDefinition.h"
#include "CSChallengeDefinition.h"
#include "../Run/CSRunSetup.h"
#include "CSWeaponDefinition.h"
#include "Engine/AssetManager.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

TArray<FCSWeaponData> FCSContentRegistry::BuildWeapons(const TArray<const UCSWeaponDefinition*>& Definitions, TArray<FString>& OutProblems)
{
	TArray<const UCSWeaponDefinition*> Sorted;
	for (const UCSWeaponDefinition* Def : Definitions)
	{
		if (!Def)
		{
			OutProblems.Add(TEXT("Weapon definition: a null entry."));
			continue;
		}
		Sorted.Add(Def);
	}
	Sorted.StableSort([](const UCSWeaponDefinition& A, const UCSWeaponDefinition& B) { return A.SortOrder < B.SortOrder; });

	TArray<FCSWeaponData> Rows;
	TSet<FName> Seen;
	for (const UCSWeaponDefinition* Def : Sorted)
	{
		const FCSWeaponData& W = Def->Data;
		const FString Name = Def->GetPathName();
		if (W.Id.IsNone())
		{
			OutProblems.Add(FString::Printf(TEXT("Weapon definition %s has no id."), *Name));
		}
		else if (Seen.Contains(W.Id))
		{
			OutProblems.Add(FString::Printf(TEXT("Weapon definition %s repeats the id %s."), *Name, *W.Id.ToString()));
		}
		else if (W.Mesh.IsNull())
		{
			OutProblems.Add(FString::Printf(TEXT("Weapon %s names no mesh."), *W.Id.ToString()));
		}
		else if (!(W.StrikeStart > 0.f && W.StrikeEnd > W.StrikeStart))
		{
			OutProblems.Add(FString::Printf(TEXT("Weapon %s: its striking part (%g to %g cm) is not 0 < start < end."), *W.Id.ToString(), W.StrikeStart, W.StrikeEnd));
		}
		else
		{
			Seen.Add(W.Id);
			Rows.Add(W);
		}
	}
	return Rows;
}

TArray<FCSStrikeMoveData> FCSContentRegistry::BuildMoves(const TArray<const UCSStrikeMoveDefinition*>& Definitions, TArray<FString>& OutProblems)
{
	TMap<ECSStrikeMove, FCSStrikeMoveData> ByMove;
	TSet<FName> Ids;
	bool bValid = true;
	for (const UCSStrikeMoveDefinition* Def : Definitions)
	{
		if (!Def)
		{
			OutProblems.Add(TEXT("Move definition: a null entry."));
			bValid = false;
			continue;
		}
		const FCSStrikeMoveData& M = Def->Data;
		const FString Name = FCSStrikeMoveData::Describe(M.Move);
		FString Problem;
		if (Def->Id.IsNone())
		{
			Problem = FString::Printf(TEXT("Move definition %s has no id."), *Def->GetPathName());
		}
		else if (Ids.Contains(Def->Id))
		{
			Problem = FString::Printf(TEXT("Move definition %s repeats the id %s."), *Def->GetPathName(), *Def->Id.ToString());
		}
		else if (ByMove.Contains(M.Move))
		{
			Problem = FString::Printf(TEXT("Two move definitions are the %s."), *Name);
		}
		else if (M.Clip.IsNull())
		{
			Problem = FString::Printf(TEXT("The %s has no clip."), *Name);
		}
		else if (!(M.ActiveStart >= 0.f && M.ActiveEnd > M.ActiveStart))
		{
			Problem = FString::Printf(TEXT("The %s: its active window (%g to %g s) is not 0 <= start < end."), *Name, M.ActiveStart, M.ActiveEnd);
		}
		if (!Problem.IsEmpty())
		{
			OutProblems.Add(Problem);
			bValid = false;
			continue;
		}
		Ids.Add(Def->Id);
		ByMove.Add(M.Move, M);
	}
	TArray<FCSStrikeMoveData> Rows;
	const UEnum* Enum = StaticEnum<ECSStrikeMove>();
	const int32 Count = Enum->NumEnums() - 1;  // the generated _MAX entry
	for (int32 i = 0; i < Count; ++i)
	{
		const ECSStrikeMove Move = ECSStrikeMove(Enum->GetValueByIndex(i));
		if (const FCSStrikeMoveData* Found = ByMove.Find(Move))
		{
			Rows.Add(*Found);
		}
		else
		{
			OutProblems.Add(FString::Printf(TEXT("No move definition for the %s."), *FCSStrikeMoveData::Describe(Move)));
			bValid = false;
		}
	}
	// A partial set would leave a move without a row: the built-in rows stay in use instead.
	return bValid ? Rows : TArray<FCSStrikeMoveData>();
}

namespace
{
	/** Every primary asset of Type, loaded; one problem line per asset that would not load. */
	template <typename T>
	TArray<const T*> CSContentLoadAll(UAssetManager& Manager, const FPrimaryAssetType& Type, TArray<FString>& OutProblems)
	{
		TArray<const T*> Out;
		TArray<FPrimaryAssetId> Ids;
		Manager.GetPrimaryAssetIdList(Type, Ids);
		for (const FPrimaryAssetId& Id : Ids)
		{
			if (const T* Def = Cast<T>(Manager.GetPrimaryAssetPath(Id).TryLoad()))
			{
				Out.Add(Def);
			}
			else
			{
				OutProblems.Add(FString::Printf(TEXT("Definition %s could not be loaded."), *Id.ToString()));
			}
		}
		return Out;
	}
}

UCSContentSubsystem* UCSContentSubsystem::Get(const UObject* WorldContext)
{
	const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UCSContentSubsystem>() : nullptr;
}

void UCSContentSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Reload();
}

void UCSContentSubsystem::Reload()
{
	Problems.Reset();
	if (!UAssetManager::IsInitialized())
	{
		Problems.Add(TEXT("The Asset Manager is not ready; the built-in content is used."));
		UE_LOG(LogCombatSimulator, Error, TEXT("Content: %s"), *Problems.Last());
		return;
	}
	UAssetManager& Manager = UAssetManager::Get();
	TArray<FPrimaryAssetId> Ids;
	Manager.GetPrimaryAssetIdList(UCSWeaponDefinition::AssetType, Ids);
	TArray<const UCSWeaponDefinition*> Weapons;
	for (const FPrimaryAssetId& Id : Ids)
	{
		const FSoftObjectPath Path = Manager.GetPrimaryAssetPath(Id);
		if (const UCSWeaponDefinition* Def = Cast<UCSWeaponDefinition>(Path.TryLoad()))
		{
			Weapons.Add(Def);
		}
		else
		{
			Problems.Add(FString::Printf(TEXT("Weapon definition %s could not be loaded."), *Id.ToString()));
		}
	}
	TArray<FCSWeaponData> Rows = FCSContentRegistry::BuildWeapons(Weapons, Problems);
	for (const FString& Problem : Problems)
	{
		UE_LOG(LogCombatSimulator, Error, TEXT("Content: %s"), *Problem);
	}
	if (Rows.Num() == 0)
	{
		UE_LOG(LogCombatSimulator, Error, TEXT("Content: no weapon definitions; the built-in weapons are used."));
	}
	UE_LOG(LogCombatSimulator, Log, TEXT("Content: %d weapon(s) registered from definition assets."), Rows.Num());
	FCSWeaponData::SetRegistered(MoveTemp(Rows));

	TArray<FString> MoveProblems;
	TArray<const UCSStrikeMoveDefinition*> Moves = CSContentLoadAll<UCSStrikeMoveDefinition>(Manager, UCSStrikeMoveDefinition::AssetType, MoveProblems);
	TArray<FCSStrikeMoveData> MoveRows = FCSContentRegistry::BuildMoves(Moves, MoveProblems);
	for (const FString& Problem : MoveProblems)
	{
		UE_LOG(LogCombatSimulator, Error, TEXT("Content: %s"), *Problem);
	}
	UE_LOG(LogCombatSimulator, Log, TEXT("Content: %d strike move(s) registered from definition assets."), MoveRows.Num());
	FCSStrikeMoveData::SetRegistered(MoveTemp(MoveRows));
	Problems.Append(MoveProblems);

	Styles.Reset();
	TArray<FString> StyleProblems;
	for (const UCSOpponentStyle* Style : CSContentLoadAll<UCSOpponentStyle>(Manager, UCSOpponentStyle::AssetType, StyleProblems))
	{
		if (Style->Id.IsNone() || Styles.Contains(Style->Id))
		{
			StyleProblems.Add(FString::Printf(TEXT("Opponent style %s has no id or repeats one."), *Style->GetPathName()));
			continue;
		}
		Styles.Add(Style->Id, const_cast<UCSOpponentStyle*>(Style));
	}
	if (!Styles.Contains(TEXT("standard")))
	{
		StyleProblems.Add(TEXT("No opponent style with the id standard."));
	}
	for (const FString& Problem : StyleProblems)
	{
		UE_LOG(LogCombatSimulator, Error, TEXT("Content: %s"), *Problem);
	}
	Problems.Append(StyleProblems);

	Arenas.Reset();
	TArray<FString> ArenaProblems;
	for (const UCSArenaDefinition* Arena : CSContentLoadAll<UCSArenaDefinition>(Manager, UCSArenaDefinition::AssetType, ArenaProblems))
	{
		if (Arena->Id.IsNone() || Arena->Map.IsNull())
		{
			ArenaProblems.Add(FString::Printf(TEXT("Arena %s has no id or no map."), *Arena->GetPathName()));
			continue;
		}
		Arenas.Add(const_cast<UCSArenaDefinition*>(Arena));
	}
	Arenas.StableSort([](const UCSArenaDefinition& A, const UCSArenaDefinition& B) { return A.SortOrder < B.SortOrder; });
	for (const FString& Problem : ArenaProblems)
	{
		UE_LOG(LogCombatSimulator, Error, TEXT("Content: %s"), *Problem);
	}
	Problems.Append(ArenaProblems);

	Challenges.Reset();
	TArray<FString> ChallengeProblems;
	for (const UCSChallengeDefinition* Challenge : CSContentLoadAll<UCSChallengeDefinition>(Manager, UCSChallengeDefinition::AssetType, ChallengeProblems))
	{
		FCSRunSetup Setup;
		TArray<FString> Notes;
		if (Challenge->Id.IsNone() || !Challenge->ReadSetup(Setup, Notes))
		{
			ChallengeProblems.Add(FString::Printf(TEXT("Challenge %s has no id or a setup that does not read (%s)."), *Challenge->GetPathName(), *FString::Join(Notes, TEXT("; "))));
			continue;
		}
		Challenges.Add(const_cast<UCSChallengeDefinition*>(Challenge));
	}
	Challenges.StableSort([](const UCSChallengeDefinition& A, const UCSChallengeDefinition& B) { return A.LadderIndex < B.LadderIndex; });
	for (const FString& Problem : ChallengeProblems)
	{
		UE_LOG(LogCombatSimulator, Error, TEXT("Content: %s"), *Problem);
	}
	Problems.Append(ChallengeProblems);
}

TSet<FPrimaryAssetId> UCSContentSubsystem::GetLockable() const
{
	TSet<FPrimaryAssetId> Out;
	for (const UCSChallengeDefinition* Challenge : Challenges)
	{
		Out.Append(Challenge->Unlocks);
	}
	return Out;
}

TArray<FString> UCSContentSubsystem::GetArenaMapPackages() const
{
	TArray<FString> Out;
	for (const UCSArenaDefinition* Arena : Arenas)
	{
		Out.Add(Arena->Map.ToSoftObjectPath().GetLongPackageName());
	}
	return Out;
}

UCSOpponentStyle* UCSContentSubsystem::FindStyle(FName Id) const
{
	const TObjectPtr<UCSOpponentStyle>* Found = Styles.Find(Id);
	return Found ? Found->Get() : nullptr;
}
