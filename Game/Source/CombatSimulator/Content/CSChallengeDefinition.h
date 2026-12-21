#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CSChallengeDefinition.generated.h"

struct FCSRunStats;
struct FCSRunSetup;
enum class ECSRunEnd : uint8;

/** A medal for a challenge (decision 0032): bronze for the goal, silver and gold for doing it better. */
UENUM(BlueprintType)
enum class ECSMedal : uint8
{
	None,
	Bronze,
	Silver,
	Gold,
};

/** What a challenge asks for. */
UENUM(BlueprintType)
enum class ECSChallengeGoal : uint8
{
	/** Knock opponents down GoalCount times. */
	Knockdowns,
	/** Last GoalCount seconds without the run being ended by hand. */
	SurviveSeconds,
	/** Land GoalCount strikes. */
	LandStrikes,
	/** Meet the run's own end (its knockdown goal or time limit) without being knocked down once. */
	NoKnockdownsTaken,
};

/**
 * One challenge of the ladder as a data asset (decision 0032), primary asset type "CSChallenge": a
 * fixed run setup and loadout, a goal, the times for silver and gold, and the content a medal
 * unlocks for the sandbox. Content no challenge unlocks is free from the start.
 */
UCLASS(BlueprintType)
class COMBATSIMULATOR_API UCSChallengeDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** "CSChallenge". */
	static const FPrimaryAssetType AssetType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	FName Id;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	FText Title;

	/** One line under the title on the briefing. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	FText Briefing;

	/** The run, as FCSRunSetup::ToJson writes it (versioned; older versions migrate on read). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge", meta = (MultiLine = true))
	FString SetupJson;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	ECSChallengeGoal Goal = ECSChallengeGoal::Knockdowns;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge", meta = (ClampMin = "1"))
	int32 GoalCount = 1;

	/** The goal met within this long earns silver, s; 0: no silver by time. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge", meta = (Units = "s"))
	float SilverSeconds = 0.f;

	/** The goal met within this long earns gold, s; 0: no gold by time. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge", meta = (Units = "s"))
	float GoldSeconds = 0.f;

	/** What any medal on this challenge unlocks for the sandbox. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	TArray<FPrimaryAssetId> Unlocks;

	/** Its place on the ladder, from 0. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	int32 LadderIndex = 0;

	/** The weapon the player fights with here, by id; none for bare hands. Fixed, so medal times stay fair. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	FName PlayerWeaponId;

	/** The strikes the player may throw here, by move id; empty for every move. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Challenge")
	TArray<FName> PlayerMoves;

	/** The medal a finished run earns: None when the goal was not met. */
	ECSMedal MedalFor(const FCSRunStats& Stats, ECSRunEnd End) const;

	/** The run setup, read from SetupJson. False (and the default setup) when it does not read. */
	bool ReadSetup(FCSRunSetup& OutSetup, TArray<FString>& OutNotes) const;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return FPrimaryAssetId(AssetType, Id); }
};
