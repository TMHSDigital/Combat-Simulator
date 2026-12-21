#include "CSArenaDefinition.h"

#include "Misc/PackageName.h"

const FPrimaryAssetType UCSArenaDefinition::AssetType(TEXT("CSArena"));

FString UCSArenaDefinition::MapName() const
{
	return FPackageName::GetShortName(Map.ToSoftObjectPath().GetLongPackageName());
}
