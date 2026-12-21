#pragma once

#include "CoreMinimal.h"
#include "CSStrikeMove.h"
#include "CSWeapon.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CSContentSubsystem.generated.h"

class UCSWeaponDefinition;
class UCSStrikeMoveDefinition;
class UCSOpponentStyle;
class UCSArenaDefinition;
class UCSChallengeDefinition;

/**
 * Turns definition assets into the rows the game reads, and says what is wrong with them
 * (decision 0032). Pure: no logging, no registration, so tests can feed it any definitions.
 */
struct COMBATSIMULATOR_API FCSContentRegistry
{
	/**
	 * The valid weapons, ordered by SortOrder (ties keep their order). A definition is left out, with
	 * one line in OutProblems, when it is null, has no id, repeats an earlier id, names no mesh, or its
	 * striking part is not 0 < StrikeStart < StrikeEnd.
	 */
	static TArray<FCSWeaponData> BuildWeapons(const TArray<const UCSWeaponDefinition*>& Definitions, TArray<FString>& OutProblems);

	/**
	 * The strike moves, one per ECSStrikeMove in enum order, or nothing (the built-in rows stay in
	 * use) when any move is missing or invalid: no id, a repeated id or move, no clip, or an active
	 * window that is not 0 <= start < end.
	 */
	static TArray<FCSStrikeMoveData> BuildMoves(const TArray<const UCSStrikeMoveDefinition*>& Definitions, TArray<FString>& OutProblems);
};

/**
 * Loads every content definition through the Asset Manager when the game starts, logs what is
 * wrong with them as errors (which fail a play-test), and registers the valid rows with the
 * plugin's tables. With no valid definitions the built-in tables stay in use.
 */
UCLASS()
class COMBATSIMULATOR_API UCSContentSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static UCSContentSubsystem* Get(const UObject* WorldContext);

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Loads, validates and registers every definition again. */
	void Reload();

	/** The challenges in ladder order. */
	const TArray<TObjectPtr<UCSChallengeDefinition>>& GetChallenges() const { return Challenges; }

	/** Every content id some challenge unlocks: everything else is free (decision 0032). */
	TSet<FPrimaryAssetId> GetLockable() const;

	/** The arenas' maps as long package names ("/Game/Maps/L_Plane"), in arena order. */
	TArray<FString> GetArenaMapPackages() const;

	/** The opponent style with Id, or null. */
	UCSOpponentStyle* FindStyle(FName Id) const;

	/** What was wrong with the definitions at the last load, one line each. */
	const TArray<FString>& GetProblems() const { return Problems; }

private:
	TArray<FString> Problems;

	/** The challenges in ladder order, kept loaded. */
	UPROPERTY()
	TArray<TObjectPtr<UCSChallengeDefinition>> Challenges;

	/** The arenas in their order, kept loaded. */
	UPROPERTY()
	TArray<TObjectPtr<UCSArenaDefinition>> Arenas;

	/** The opponent styles by id, kept loaded. */
	UPROPERTY()
	TMap<FName, TObjectPtr<UCSOpponentStyle>> Styles;
};
