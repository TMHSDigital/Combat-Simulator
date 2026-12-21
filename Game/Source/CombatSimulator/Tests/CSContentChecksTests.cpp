// The checks that keep broken content from passing unseen (final review of the build-out's Phase 0)
// (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.ContentChecks).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR

#include "../CSStartupCheck.h"
#include "../Content/CSChallengeDefinition.h"
#include "../Content/CSContentSubsystem.h"
#include "../Playtest/CSPlaytestLogWatch.h"
#include "../Run/CSRunSetup.h"
#include "CSWeapon.h"
#include "CSWeaponDefinition.h"
#include "UObject/StrongObjectPtr.h"

namespace CSContentChecksTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	FCSContentIndex Known()
	{
		FCSContentIndex K;
		K.ArenaMaps = {TEXT("L_Plane")};
		K.Weapons = {TEXT("police_baton")};
		K.Moves = {TEXT("jab")};
		K.Content = {FPrimaryAssetId(TEXT("CSWeapon"), TEXT("police_baton"))};
		return K;
	}

	UCSChallengeDefinition* Good()
	{
		UCSChallengeDefinition* C = NewObject<UCSChallengeDefinition>(GetTransientPackage());
		C->Id = TEXT("c");
		C->Title = FText::FromString(TEXT("C"));
		C->SetupJson = TEXT("{\"version\":3,\"map\":\"L_Plane\",\"values\":{}}");
		return C;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentChecksChallengeTest, "CombatSimulator.CS.ContentChecks.ChallengeNamesOnlyWhatLoaded", CSContentChecksTests::TestFlags)
bool FCSContentChecksChallengeTest::RunTest(const FString& Parameters)
{
	using namespace CSContentChecksTests;
	TArray<FString> P;
	TStrongObjectPtr<UCSChallengeDefinition> C(Good());
	TestTrue(TEXT("A challenge naming only what loaded passes"), FCSContentRegistry::CheckChallenge(*C, Known(), P));
	TestEqual(TEXT("With no problem"), P.Num(), 0);

	auto Fails = [&](const TCHAR* What, TFunction<void(UCSChallengeDefinition&)> Break)
	{
		TStrongObjectPtr<UCSChallengeDefinition> Bad(Good());
		Break(*Bad);
		TArray<FString> Found;
		TestFalse(What, FCSContentRegistry::CheckChallenge(*Bad, Known(), Found));
		TestTrue(FString(What) + TEXT(": says why"), Found.Num() > 0);
	};
	Fails(TEXT("No title"), [](UCSChallengeDefinition& X) { X.Title = FText::GetEmpty(); });
	Fails(TEXT("A map that is no arena"), [](UCSChallengeDefinition& X) { X.SetupJson = TEXT("{\"version\":3,\"map\":\"L_Nowhere\",\"values\":{}}"); });
	Fails(TEXT("A setup that reads with notes"), [](UCSChallengeDefinition& X) { X.SetupJson = TEXT("{\"version\":3,\"map\":\"L_Plane\",\"weapons\":{\"player\":\"spoon\"},\"values\":{}}"); });
	Fails(TEXT("An unknown loadout weapon"), [](UCSChallengeDefinition& X) { X.PlayerWeaponId = TEXT("spoon"); });
	Fails(TEXT("An unknown move"), [](UCSChallengeDefinition& X) { X.PlayerMoves = {TEXT("jab"), TEXT("headbutt")}; });
	Fails(TEXT("An unlock that names nothing"), [](UCSChallengeDefinition& X) { X.Unlocks = {FPrimaryAssetId(TEXT("CSWeapon"), TEXT("spoon"))}; });
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentChecksWeaponNameTest, "CombatSimulator.CS.ContentChecks.WeaponNeedsAName", CSContentChecksTests::TestFlags)
bool FCSContentChecksWeaponNameTest::RunTest(const FString& Parameters)
{
	FCSWeaponData W = FCSWeaponData::BuiltIn()[0];
	W.DisplayName = FText::GetEmpty();
	TStrongObjectPtr<UCSWeaponDefinition> Def(NewObject<UCSWeaponDefinition>(GetTransientPackage()));
	Def->Data = W;
	TArray<FString> P;
	TestEqual(TEXT("A weapon with no name is left out"), FCSContentRegistry::BuildWeapons({Def.Get()}, P).Num(), 0);
	TestEqual(TEXT("And reported"), P.Num(), 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentChecksUnregisteredTest, "CombatSimulator.CS.ContentChecks.UnregisteredAssetsAreReported", CSContentChecksTests::TestFlags)
bool FCSContentChecksUnregisteredTest::RunTest(const FString& Parameters)
{
	const FSoftObjectPath A(TEXT("/Game/Data/Weapons/DA_A.DA_A"));
	const FSoftObjectPath B(TEXT("/Game/Data/Weapons/DA_B.DA_B"));
	TestEqual(TEXT("Every asset registered: nothing to say"), FCSContentRegistry::FindUnregistered({A, B}, {B, A}).Num(), 0);
	const TArray<FString> P = FCSContentRegistry::FindUnregistered({A, B}, {A});
	TestEqual(TEXT("One asset the Asset Manager dropped"), P.Num(), 1);
	TestTrue(TEXT("Named"), P.Num() == 1 && P[0].Contains(TEXT("DA_B")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentChecksStartCheckTest, "CombatSimulator.CS.ContentChecks.StartCheckCoversAllContent", CSContentChecksTests::TestFlags)
bool FCSContentChecksStartCheckTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Everything there: passes"), UCSStartupCheck::ContentProblems(true, true, true, 2, 1, {}).Num(), 0);
	TestEqual(TEXT("No moves"), UCSStartupCheck::ContentProblems(true, false, true, 2, 1, {}).Num(), 1);
	TestEqual(TEXT("No standard style"), UCSStartupCheck::ContentProblems(true, true, false, 2, 1, {}).Num(), 1);
	TestEqual(TEXT("No arena"), UCSStartupCheck::ContentProblems(true, true, true, 0, 1, {}).Num(), 1);
	TestEqual(TEXT("No challenge"), UCSStartupCheck::ContentProblems(true, true, true, 2, 0, {}).Num(), 1);
	TestEqual(TEXT("No weapons"), UCSStartupCheck::ContentProblems(false, true, true, 2, 1, {}).Num(), 1);
	TestEqual(TEXT("A definition problem fails it too"), UCSStartupCheck::ContentProblems(true, true, true, 2, 1, {TEXT("Weapon x names no mesh.")}).Num(), 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentChecksBacklogTest, "CombatSimulator.CS.ContentChecks.PlaytestSeesEarlierErrors", CSContentChecksTests::TestFlags)
bool FCSContentChecksBacklogTest::RunTest(const FString& Parameters)
{
	FCSPlaytestLogWatch Watch;
	Watch.AddBacklog({TEXT("Weapon x names no mesh.")});
	const TArray<FCSPlaytestLogLine> Lines = Watch.Drain();
	TestEqual(TEXT("The content error is collected"), Lines.Num(), 1);
	TestTrue(TEXT("As an error"), Lines.Num() == 1 && Lines[0].Verbosity == TEXT("Error") && Lines[0].Text.Contains(TEXT("names no mesh")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentChecksKeyTest, "CombatSimulator.CS.ContentChecks.HistoryKeySkipsDefaults", CSContentChecksTests::TestFlags)
bool FCSContentChecksKeyTest::RunTest(const FString& Parameters)
{
	FCSRunSetup S;
	const FString Plain = S.Key();
	TestFalse(TEXT("A value at its default is not in the key, so a new row never splits a setup"), Plain.Contains(TEXT("Spacing=")));
	S.SetValue(TEXT("Spacing"), 300.f);
	TestTrue(TEXT("A changed value is"), S.Key().Contains(TEXT("Spacing=300")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentChecksWeaponRowsTest, "CombatSimulator.CS.ContentChecks.WeaponChoicesFollowTheRegistry", CSContentChecksTests::TestFlags)
bool FCSContentChecksWeaponRowsTest::RunTest(const FString& Parameters)
{
	const TArray<FCSWeaponData> Saved = FCSWeaponData::HasRegistered() ? FCSWeaponData::All() : TArray<FCSWeaponData>();
	const FCSRunRow* Before = FCSRunSetup::FindRow(TEXT("PlayerWeapon"));
	TestNotNull(TEXT("The weapon row"), Before);
	FCSWeaponData::SetRegistered({FCSWeaponData::BuiltIn()[0], FCSWeaponData::BuiltIn()[1]});
	const FCSRunRow* Two = FCSRunSetup::FindRow(TEXT("PlayerWeapon"));
	TestTrue(TEXT("Two weapons registered: none and the two"), Two && Two->Choices.Num() == 3 && Two->Max == 2.f);
	FCSWeaponData::SetRegistered(Saved);
	const FCSRunRow* After = FCSRunSetup::FindRow(TEXT("PlayerWeapon"));
	TestTrue(TEXT("Back to every weapon"), After && After->Choices.Num() == FCSWeaponData::All().Num() + 1);
	return true;
}

#endif
