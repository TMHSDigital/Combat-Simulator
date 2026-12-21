#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CSArenaDefinition.generated.h"

class UTexture2D;
class UWorld;

/**
 * A place to fight as a data asset (decision 0032), primary asset type "CSArena": the map, how it is
 * named to players, its preview and the fixed cameras that photograph it. The Run tab lists arenas
 * from these; a run setup names its arena by the map's short name.
 */
UCLASS(BlueprintType)
class COMBATSIMULATOR_API UCSArenaDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** "CSArena". */
	static const FPrimaryAssetType AssetType;

	/** "training_plane", "movement_gym". */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Arena")
	FName Id;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Arena")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Arena")
	TSoftObjectPtr<UWorld> Map;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Arena")
	TSoftObjectPtr<UTexture2D> Preview;

	/** The fixed capture cameras of this arena (docs/captures/cameras.json names). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Arena")
	TArray<FName> CaptureCameras;

	/** Where it is listed among the arenas: lower first. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CS|Arena")
	int32 SortOrder = 0;

	/** The map's short package name ("L_Plane"): what a run setup stores. */
	FString MapName() const;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return FPrimaryAssetId(AssetType, Id); }
};
