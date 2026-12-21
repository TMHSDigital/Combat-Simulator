#include "CSContentSubsystem.h"

#include "../CombatSimulator.h"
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
}
