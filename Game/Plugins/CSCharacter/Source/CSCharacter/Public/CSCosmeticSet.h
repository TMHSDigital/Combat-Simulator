#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CSCosmeticSet.generated.h"

class USkeletalMesh;

/**
 * A look as a data asset (decision 0034), primary asset type "CSCosmeticSet": clothing and gear
 * from a period (a Roman legionary off duty, a Greek wrestler, ...) worn over the one realistic body.
 * Pieces follow the body through the leader pose and never change combat: no collision, no physics,
 * and the hands stay bare.
 */
UCLASS(BlueprintType)
class CSCHARACTER_API UCSCosmeticSet : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** "CSCosmeticSet". */
	static const FPrimaryAssetType AssetType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Look")
	FName Id;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Look")
	FText DisplayName;

	/** "Rome, 1st century". */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Look")
	FText Era;

	/** Skeletal meshes made for the base skeleton, each worn as its own component. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Look")
	TArray<TSoftObjectPtr<USkeletalMesh>> Pieces;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return FPrimaryAssetId(AssetType, Id); }
};
