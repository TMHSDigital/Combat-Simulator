// Run setups and history by id (decision 0032): files from 0.1.37 load the same, weapons are saved by
// id, and the history ranks runs by a stable key (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.RunFiles).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR

#include "../Content/CSArenaDefinition.h"
#include "../Content/CSContentSubsystem.h"
#include "../Run/CSRunHistory.h"
#include "../Run/CSRunSetup.h"
#include "../Run/CSRunStats.h"
#include "Engine/AssetManager.h"

namespace CSRunMigrationTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	// A RunSetup.json as build 0.1.37 wrote it (version 2: weapons as 1 + an index into the six).
	const TCHAR* V2Setup = TEXT("{\"version\":2,\"map\":\"L_Plane\",\"values\":{\"Dummies\":2,\"Formation\":0,\"Distance\":400,"
		"\"Spacing\":300,\"Opponents\":1,\"OpponentWindup\":0.7,\"Stamina\":1,\"StaminaRecovery\":1,\"PlayerWeapon\":2,"
		"\"OpponentWeapon\":6,\"FloorWeapons\":0,\"Launchers\":0,\"TimeLimit\":60,\"KnockdownGoal\":3}}");
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSRunFilesV2MigratesTest, "CombatSimulator.CS.RunFiles.Version2SetupMigrates", CSRunMigrationTests::TestFlags)
bool FCSRunFilesV2MigratesTest::RunTest(const FString& Parameters)
{
	using namespace CSRunMigrationTests;
	FCSRunSetup Setup;
	TArray<FString> Notes;
	if (!TestTrue(TEXT("A 0.1.37 setup loads"), FCSRunSetup::FromJson(V2Setup, Setup, Notes)))
	{
		return true;
	}
	TestEqual(TEXT("No notes"), Notes.Num(), 0);
	TestEqual(TEXT("Its player weapon is the nail bat (index 2)"), Setup.GetPlayerWeaponId(), FName(TEXT("nail_bat")));
	TestEqual(TEXT("Its opponents' weapon is the police baton (index 6)"), Setup.GetOpponentWeaponId(), FName(TEXT("police_baton")));
	TestEqual(TEXT("The numbers are kept"), Setup.Dummies, 2);
	TestEqual(TEXT("The opponents fight in the standard style"), Setup.OpponentStyle, FName(TEXT("standard")));
	const FString Saved = Setup.ToJson();
	// The writer pretty-prints: compare without white space.
	FString Compact = Saved;
	for (const TCHAR* Space : {TEXT(" "), TEXT("\t"), TEXT("\r"), TEXT("\n")})
	{
		Compact.ReplaceInline(Space, TEXT(""));
	}
	TestTrue(TEXT("Saved as version 3"), Compact.Contains(TEXT("\"version\":3")));
	TestTrue(TEXT("The weapons are saved by id"), Compact.Contains(TEXT("\"player\":\"nail_bat\"")) && Compact.Contains(TEXT("\"opponent\":\"police_baton\"")));
	TestFalse(TEXT("Not by index"), Compact.Contains(TEXT("\"PlayerWeapon\"")));
	FCSRunSetup Again;
	TArray<FString> Notes2;
	TestTrue(TEXT("Version 3 reads back"), FCSRunSetup::FromJson(Saved, Again, Notes2) && Again == Setup);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSRunFilesUnknownIdTest, "CombatSimulator.CS.RunFiles.UnknownWeaponIdAndNewerVersion", CSRunMigrationTests::TestFlags)
bool FCSRunFilesUnknownIdTest::RunTest(const FString& Parameters)
{
	FCSRunSetup Setup;
	TArray<FString> Notes;
	const TCHAR* UnknownWeapon = TEXT("{\"version\":3,\"map\":\"L_Plane\",\"weapons\":{\"player\":\"laser_sword\",\"opponent\":\"\"},\"values\":{}}");
	TestTrue(TEXT("A setup naming an unknown weapon still loads"), FCSRunSetup::FromJson(UnknownWeapon, Setup, Notes));
	TestEqual(TEXT("With no weapon"), Setup.GetPlayerWeaponId(), FName());
	TestTrue(TEXT("And a note naming it"), Notes.ContainsByPredicate([](const FString& N) { return N.Contains(TEXT("laser_sword")); }));
	TArray<FString> Notes2;
	TestFalse(TEXT("A version 4 setup is refused whole"), FCSRunSetup::FromJson(TEXT("{\"version\":4,\"map\":\"L_Plane\",\"values\":{}}"), Setup, Notes2));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSRunFilesHistoryKeyTest, "CombatSimulator.CS.RunFiles.HistoryRanksByKey", CSRunMigrationTests::TestFlags)
bool FCSRunFilesHistoryKeyTest::RunTest(const FString& Parameters)
{
	FCSRunSetup Line;
	Line.Map = TEXT("L_Plane");
	FCSRunSetup Wide = Line;
	Wide.Spacing = 600.f;
	TestNotEqual(TEXT("Different spacing, different key"), Line.Key(), Wide.Key());
	FCSRunSetup Same = Line;
	TestEqual(TEXT("The same setup, the same key"), Line.Key(), Same.Key());

	FCSRunHistory History;
	FCSRunStats Stats;
	History.Add(FCSRunRecord::Make(Line, Stats, ECSRunEnd::Manual, FDateTime(2026, 12, 20)));
	TestEqual(TEXT("A new record carries the key"), History.Runs.Last().SetupKey, Line.Key());
	TestNotNull(TEXT("Best finds it by key"), History.Best(Line));
	TestNull(TEXT("Not for the other spacing"), History.Best(Wide));

	// A record from 0.1.37 has no key: it is matched by its setup text, as before.
	FCSRunRecord Old = History.Runs.Last();
	Old.SetupKey.Reset();
	FCSRunHistory OldHistory;
	OldHistory.Add(Old);
	TestNotNull(TEXT("An old record is found by its text"), OldHistory.Best(Line));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSRunFilesArenasTest, "CombatSimulator.CS.RunFiles.ArenasAreData", CSRunMigrationTests::TestFlags)
bool FCSRunFilesArenasTest::RunTest(const FString& Parameters)
{
	TArray<FString> Maps;
	TArray<FPrimaryAssetId> Ids;
	UAssetManager::Get().GetPrimaryAssetIdList(UCSArenaDefinition::AssetType, Ids);
	for (const FPrimaryAssetId& Id : Ids)
	{
		if (const UCSArenaDefinition* Arena = Cast<UCSArenaDefinition>(UAssetManager::Get().GetPrimaryAssetPath(Id).TryLoad()))
		{
			Maps.Add(Arena->MapName());
		}
	}
	Maps.Sort();
	TestEqual(TEXT("The two arenas are the movement gym and the training plane"), FString::Join(Maps, TEXT(",")), FString(TEXT("L_MovementGym,L_Plane")));
	return true;
}

#endif
