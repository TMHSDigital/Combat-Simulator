#pragma once

#include "CoreMinimal.h"
#include "CSOpponentController.h"
#include "Engine/DataAsset.h"
#include "CSOpponentStyle.generated.h"

/**
 * The numbers an opponent fights by. Defaults are the opponent as it fought before styles (decision
 * 0019, 0020): ACSOpponentController copies them from its style when it possesses a fighter.
 */
USTRUCT(BlueprintType)
struct COMBATSIMULATOR_API FCSOpponentTuning
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent")
	TArray<FCSOpponentAttack> Pattern = ACSOpponentController::DefaultPattern();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent")
	FCSOpponentAttack LowAttack = ACSOpponentController::DefaultLowAttack();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "cm"))
	float AttackDistance = 125.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "cm"))
	float KickExtraDistance = 25.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "cm"))
	float FightRange = 1500.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "cm"))
	float JogDistance = 450.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "s"))
	float RecoverSeconds = 0.5f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "s"))
	float BackOffSeconds = 0.6f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "s"))
	float CircleSecondsMin = 0.8f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "s"))
	float CircleSecondsMax = 1.6f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "cm"))
	float CircleDistance = 220.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent", meta = (Units = "cm"))
	float WaitDistance = 250.f;
};

/**
 * One way of fighting as a data asset (decision 0032), primary asset type "CSOpponentStyle". A look
 * (decision 0034) is separate: any style can wear any look.
 */
UCLASS(BlueprintType)
class COMBATSIMULATOR_API UCSOpponentStyle : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** "CSOpponentStyle". */
	static const FPrimaryAssetType AssetType;

	/** "standard", later "brawler", "boxer", ... */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent")
	FName Id;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent")
	FCSOpponentTuning Tuning;

	/** The weapon it likes to hold, by weapon id; none for bare hands. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent")
	FName PreferredWeapon;

	/** The look it wears unless a run or challenge gives another, by cosmetic set id (decision 0034). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Opponent")
	FName DefaultLook;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return FPrimaryAssetId(AssetType, Id); }
};
