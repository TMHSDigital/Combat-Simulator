#pragma once

#include "CoreMinimal.h"
#include "CSWeapon.h"
#include "Engine/DataAsset.h"
#include "CSWeaponDefinition.generated.h"

/**
 * One weapon as a data asset (decision 0032): the row the game reads, found through the Asset
 * Manager as primary asset type "CSWeapon". The plugin assumes no content path: the game finds
 * these assets and registers their rows with FCSWeaponData::SetRegistered.
 */
UCLASS(BlueprintType)
class CSCHARACTER_API UCSWeaponDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** "CSWeapon". */
	static const FPrimaryAssetType AssetType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Weapon")
	FCSWeaponData Data;

	/** Where it is listed among the weapons (menus, run choices): lower first. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Weapon")
	int32 SortOrder = 0;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return FPrimaryAssetId(AssetType, Data.Id); }
};
