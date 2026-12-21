#pragma once

#include "CoreMinimal.h"
#include "CSStrikeMove.h"
#include "Engine/DataAsset.h"
#include "CSStrikeMoveDefinition.generated.h"

/**
 * One strike move as a data asset (decision 0032), primary asset type "CSStrikeMove". The game finds
 * these and registers their rows with FCSStrikeMoveData::SetRegistered; every ECSStrikeMove needs one.
 */
UCLASS(BlueprintType)
class CSCHARACTER_API UCSStrikeMoveDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** "CSStrikeMove". */
	static const FPrimaryAssetType AssetType;

	/** "jab", "straight", "left_hook", ... */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Strike")
	FName Id;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Strike")
	FCSStrikeMoveData Data;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return FPrimaryAssetId(AssetType, Id); }
};
