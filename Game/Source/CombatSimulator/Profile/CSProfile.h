#pragma once

#include "CoreMinimal.h"
#include "../Content/CSChallengeDefinition.h"
#include "GameFramework/SaveGame.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CSProfile.generated.h"

/**
 * What a player has earned on this machine (decision 0032): the best medal per challenge and the
 * content the medals unlocked. Saved as a save game ("Profile" slot).
 */
UCLASS()
class COMBATSIMULATOR_API UCSProfile : public USaveGame
{
	GENERATED_BODY()

public:
	/** The version this build writes. A profile from a newer build is used but never written over. */
	static constexpr int32 CurrentVersion = 1;

	UPROPERTY()
	int32 Version = CurrentVersion;

	/** The best medal earned on each challenge, by challenge id. */
	UPROPERTY()
	TMap<FName, ECSMedal> Medals;

	/** Content a medal unlocked. */
	UPROPERTY()
	TSet<FPrimaryAssetId> Unlocked;

	/** The first-run controls guide was finished or skipped. */
	UPROPERTY()
	bool bControlsGuideSeen = false;

	/** The best medal on ChallengeId; None if never earned. */
	ECSMedal GetMedal(FName ChallengeId) const;

	/**
	 * Records a finished challenge: keeps the better of the old and new medal, and with any medal adds
	 * Rewards to Unlocked. True when anything changed (the profile needs saving).
	 */
	bool RecordMedal(FName ChallengeId, ECSMedal Medal, const TArray<FPrimaryAssetId>& Rewards);

	/** Whether Content may be used: content no challenge rewards (not in Lockable) is always free. */
	bool IsUnlocked(const FPrimaryAssetId& Content, const TSet<FPrimaryAssetId>& Lockable) const;
};

/** Reading and writing the profile file. */
struct COMBATSIMULATOR_API FCSProfileStore
{
	/**
	 * Loads Slot. No file: a new profile, writable. A file that cannot be read, or from a newer build:
	 * a new profile (or the newer one as read), marked read-only so the file is never written over,
	 * with a note for the log.
	 */
	static UCSProfile* Load(const FString& Slot, bool& bOutReadOnly, FString& OutNote);

	/** Writes Profile to Slot unless bReadOnly. True when written. */
	static bool Save(UCSProfile* Profile, const FString& Slot, bool bReadOnly);

	/** False for scripted runs (a play-test, a capture, the release start check) and automation tests: they never touch the player's profile. */
	static bool ShouldUseFile(const TCHAR* CommandLine, bool bAutomationTesting);
};

/** The player's profile for the game's lifetime: loaded at start, saved when it changes. */
UCLASS()
class COMBATSIMULATOR_API UCSProfileSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static constexpr const TCHAR* SlotName = TEXT("Profile");

	static UCSProfileSubsystem* Get(const UObject* WorldContext);

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UCSProfile* GetProfile() const { return Profile; }

	/** Records a medal on a challenge (its rewards unlock) and saves when that changed anything. */
	void RecordMedal(const UCSChallengeDefinition& Challenge, ECSMedal Medal);

	/** Whether Content may be used, given every challenge's rewards. */
	bool IsUnlocked(const FPrimaryAssetId& Content) const;

	bool IsUsingFile() const { return bUseFile; }

private:
	UPROPERTY()
	TObjectPtr<UCSProfile> Profile;

	bool bUseFile = false;
	bool bReadOnly = false;
};
