#include "CSProfile.h"

#include "../CombatSimulator.h"
#include "../Content/CSContentSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"

ECSMedal UCSProfile::GetMedal(FName ChallengeId) const
{
	return Medals.FindRef(ChallengeId);
}

bool UCSProfile::RecordMedal(FName ChallengeId, ECSMedal Medal, const TArray<FPrimaryAssetId>& Rewards)
{
	if (Medal == ECSMedal::None)
	{
		return false;
	}
	bool bChanged = false;
	if (Medal > GetMedal(ChallengeId))
	{
		Medals.Add(ChallengeId, Medal);
		bChanged = true;
	}
	for (const FPrimaryAssetId& Reward : Rewards)
	{
		if (!Unlocked.Contains(Reward))
		{
			Unlocked.Add(Reward);
			bChanged = true;
		}
	}
	return bChanged;
}

bool UCSProfile::IsUnlocked(const FPrimaryAssetId& Content, const TSet<FPrimaryAssetId>& Lockable) const
{
	return !Lockable.Contains(Content) || Unlocked.Contains(Content);
}

UCSProfile* FCSProfileStore::Load(const FString& Slot, bool& bOutReadOnly, FString& OutNote)
{
	bOutReadOnly = false;
	if (!UGameplayStatics::DoesSaveGameExist(Slot, 0))
	{
		return NewObject<UCSProfile>();
	}
	// The engine's save game reader asserts on data that is not a save game, so only data that starts
	// like one ("GVAS") is handed to it; anything else is unreadable, never a crash.
	TArray<uint8> Bytes;
	const bool bLooksLikeSave = UGameplayStatics::LoadDataFromSlot(Bytes, Slot, 0) && Bytes.Num() >= 4
		&& FMemory::Memcmp(Bytes.GetData(), "GVAS", 4) == 0;
	UCSProfile* Loaded = bLooksLikeSave ? Cast<UCSProfile>(UGameplayStatics::LoadGameFromMemory(Bytes)) : nullptr;
	if (!Loaded)
	{
		// Never write over what could not be read: another build may understand it.
		bOutReadOnly = true;
		OutNote = FString::Printf(TEXT("the profile in slot %s could not be read; progress this session is not saved and the file is kept"), *Slot);
		return NewObject<UCSProfile>();
	}
	if (Loaded->Version > UCSProfile::CurrentVersion)
	{
		bOutReadOnly = true;
		OutNote = FString::Printf(TEXT("the profile is version %d, newer than this build's %d; it is used but not written over"), Loaded->Version, UCSProfile::CurrentVersion);
	}
	return Loaded;
}

bool FCSProfileStore::Save(UCSProfile* Profile, const FString& Slot, bool bReadOnly)
{
	return Profile && !bReadOnly && UGameplayStatics::SaveGameToSlot(Profile, Slot, 0);
}

bool FCSProfileStore::ShouldUseFile(const TCHAR* CommandLine, bool bAutomationTesting)
{
	return !bAutomationTesting && !FCString::Strifind(CommandLine, TEXT("CSPlaytest=")) && !FCString::Strifind(CommandLine, TEXT("CSCapture="))
		&& !FCString::Strifind(CommandLine, TEXT("CSSmokeTest="));
}

UCSProfileSubsystem* UCSProfileSubsystem::Get(const UObject* WorldContext)
{
	const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UCSProfileSubsystem>() : nullptr;
}

void UCSProfileSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// Decided here, before anything reads the profile: a scripted run or a test never touches the file.
	bUseFile = FCSProfileStore::ShouldUseFile(FCommandLine::Get(), GIsAutomationTesting);
	if (!bUseFile)
	{
		Profile = NewObject<UCSProfile>(this);
		return;
	}
	FString Note;
	Profile = FCSProfileStore::Load(SlotName, bReadOnly, Note);
	if (!Note.IsEmpty())
	{
		UE_LOG(LogCombatSimulator, Warning, TEXT("Profile: %s"), *Note);
	}
}

void UCSProfileSubsystem::RecordMedal(const UCSChallengeDefinition& Challenge, ECSMedal Medal)
{
	if (Profile && Profile->RecordMedal(Challenge.Id, Medal, Challenge.Unlocks) && bUseFile)
	{
		FCSProfileStore::Save(Profile, SlotName, bReadOnly);
	}
}

bool UCSProfileSubsystem::IsUnlocked(const FPrimaryAssetId& Content) const
{
	const UCSContentSubsystem* Content_ = GetGameInstance() ? GetGameInstance()->GetSubsystem<UCSContentSubsystem>() : nullptr;
	return Profile && Profile->IsUnlocked(Content, Content_ ? Content_->GetLockable() : TSet<FPrimaryAssetId>());
}
