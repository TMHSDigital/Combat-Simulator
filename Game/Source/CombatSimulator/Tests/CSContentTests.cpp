// Content as data (decision 0032): the definitions the game reads through the content registry
// (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.Content).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR

#include "../Content/CSContentSubsystem.h"
#include "CSWeapon.h"
#include "CSWeaponDefinition.h"
#include "CSStrikeMove.h"
#include "CSStrikeMoveDefinition.h"
#include "Engine/AssetManager.h"
#include "UObject/StrongObjectPtr.h"

namespace CSContentTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	/** Every weapon definition asset the Asset Manager knows, loaded. */
	TArray<const UCSWeaponDefinition*> LoadWeaponAssets()
	{
		TArray<const UCSWeaponDefinition*> Out;
		TArray<FPrimaryAssetId> Ids;
		UAssetManager::Get().GetPrimaryAssetIdList(UCSWeaponDefinition::AssetType, Ids);
		for (const FPrimaryAssetId& Id : Ids)
		{
			const FSoftObjectPath Path = UAssetManager::Get().GetPrimaryAssetPath(Id);
			if (const UCSWeaponDefinition* Def = Cast<UCSWeaponDefinition>(Path.TryLoad()))
			{
				Out.Add(Def);
			}
		}
		return Out;
	}

	TArray<const UCSStrikeMoveDefinition*> LoadMoveAssets()
	{
		TArray<const UCSStrikeMoveDefinition*> Out;
		TArray<FPrimaryAssetId> Ids;
		UAssetManager::Get().GetPrimaryAssetIdList(UCSStrikeMoveDefinition::AssetType, Ids);
		for (const FPrimaryAssetId& Id : Ids)
		{
			if (const UCSStrikeMoveDefinition* Def = Cast<UCSStrikeMoveDefinition>(UAssetManager::Get().GetPrimaryAssetPath(Id).TryLoad()))
			{
				Out.Add(Def);
			}
		}
		return Out;
	}

	UCSWeaponDefinition* Transient(const FCSWeaponData& Data, int32 SortOrder)
	{
		UCSWeaponDefinition* Def = NewObject<UCSWeaponDefinition>(GetTransientPackage());
		Def->Data = Data;
		Def->SortOrder = SortOrder;
		return Def;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentWeaponsMatchBuiltInTest, "CombatSimulator.CS.Content.WeaponsMatchBuiltIn", CSContentTests::TestFlags)
bool FCSContentWeaponsMatchBuiltInTest::RunTest(const FString& Parameters)
{
	using namespace CSContentTests;
	TArray<FString> Problems;
	const TArray<FCSWeaponData> Rows = FCSContentRegistry::BuildWeapons(LoadWeaponAssets(), Problems);
	TestEqual(TEXT("No problems in the shipped weapon assets"), Problems.Num(), 0);
	const TArray<FCSWeaponData>& Built = FCSWeaponData::BuiltIn();
	if (!TestEqual(TEXT("Six weapons"), Rows.Num(), Built.Num()))
	{
		return true;
	}
	for (int32 i = 0; i < Rows.Num(); ++i)
	{
		const FCSWeaponData& A = Rows[i];
		const FCSWeaponData& B = Built[i];
		const FString W = B.Id.ToString();
		TestEqual(W + TEXT(": id, in the same order"), A.Id, B.Id);
		TestEqual(W + TEXT(": name"), A.DisplayName.ToString(), B.DisplayName.ToString());
		TestEqual(W + TEXT(": mesh"), A.Mesh, B.Mesh);
		TestNearlyEqual(W + TEXT(": strike start"), A.StrikeStart, B.StrikeStart, 1e-4f);
		TestNearlyEqual(W + TEXT(": strike end"), A.StrikeEnd, B.StrikeEnd, 1e-4f);
		TestNearlyEqual(W + TEXT(": radius"), A.StrikeRadius, B.StrikeRadius, 1e-4f);
		TestNearlyEqual(W + TEXT(": mass"), A.MassKg, B.MassKg, 1e-4f);
		TestNearlyEqual(W + TEXT(": speed"), A.SpeedScale, B.SpeedScale, 1e-4f);
		TestNearlyEqual(W + TEXT(": effective mass"), A.EffectiveMassScale, B.EffectiveMassScale, 1e-4f);
		TestNearlyEqual(W + TEXT(": stamina"), A.StaminaScale, B.StaminaScale, 1e-4f);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentInvalidWeaponIsReportedTest, "CombatSimulator.CS.Content.InvalidWeaponIsReported", CSContentTests::TestFlags)
bool FCSContentInvalidWeaponIsReportedTest::RunTest(const FString& Parameters)
{
	using namespace CSContentTests;
	const TArray<FCSWeaponData>& Built = FCSWeaponData::BuiltIn();
	TArray<TStrongObjectPtr<UCSWeaponDefinition>> Keep;
	TArray<const UCSWeaponDefinition*> Defs;
	for (int32 i = 0; i < Built.Num(); ++i)
	{
		Keep.Emplace(Transient(Built[i], i));
		Defs.Add(Keep.Last().Get());
	}
	FCSWeaponData Duplicate = Built[0];
	Keep.Emplace(Transient(Duplicate, 10));
	Defs.Add(Keep.Last().Get());
	FCSWeaponData Backwards = Built[1];
	Backwards.Id = TEXT("backwards");
	Backwards.StrikeEnd = Backwards.StrikeStart - 1.f;
	Keep.Emplace(Transient(Backwards, 11));
	Defs.Add(Keep.Last().Get());

	TArray<FString> Problems;
	const TArray<FCSWeaponData> Rows = FCSContentRegistry::BuildWeapons(Defs, Problems);
	TestEqual(TEXT("Two problems: the duplicate id and the backwards strike part"), Problems.Num(), 2);
	TestEqual(TEXT("Only the six valid weapons are kept"), Rows.Num(), Built.Num());
	TestFalse(TEXT("The backwards one is not registered"), Rows.ContainsByPredicate([](const FCSWeaponData& W) { return W.Id == TEXT("backwards"); }));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentMovesMatchDefaultsTest, "CombatSimulator.CS.Content.MovesMatchDefaults", CSContentTests::TestFlags)
bool FCSContentMovesMatchDefaultsTest::RunTest(const FString& Parameters)
{
	using namespace CSContentTests;
	TArray<FString> Problems;
	const TArray<FCSStrikeMoveData> Rows = FCSContentRegistry::BuildMoves(LoadMoveAssets(), Problems);
	TestEqual(TEXT("No problems in the shipped move assets"), Problems.Num(), 0);
	const TArray<FCSStrikeMoveData> Defaults = FCSStrikeMoveData::Defaults();
	if (!TestEqual(TEXT("Every move has a definition"), Rows.Num(), Defaults.Num()))
	{
		return true;
	}
	for (int32 i = 0; i < Rows.Num(); ++i)
	{
		TestTrue(FCSStrikeMoveData::Describe(Defaults[i].Move) + TEXT(": the definition equals the built-in row, in move order"),
			FCSStrikeMoveData::StaticStruct()->CompareScriptStruct(&Rows[i], &Defaults[i], 0));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSContentMoveWithoutClipIsReportedTest, "CombatSimulator.CS.Content.MoveWithoutClipIsReported", CSContentTests::TestFlags)
bool FCSContentMoveWithoutClipIsReportedTest::RunTest(const FString& Parameters)
{
	TArray<TStrongObjectPtr<UCSStrikeMoveDefinition>> Keep;
	TArray<const UCSStrikeMoveDefinition*> Defs;
	for (const FCSStrikeMoveData& Row : FCSStrikeMoveData::Defaults())
	{
		UCSStrikeMoveDefinition* Def = NewObject<UCSStrikeMoveDefinition>(GetTransientPackage());
		Def->Data = Row;
		Def->Id = FName(*FCSStrikeMoveData::Describe(Row.Move));
		Keep.Emplace(Def);
		Defs.Add(Def);
	}
	Keep[2]->Data.Clip.Reset();
	TArray<FString> Problems;
	const TArray<FCSStrikeMoveData> Rows = FCSContentRegistry::BuildMoves(Defs, Problems);
	TestTrue(TEXT("The move without a clip is reported"), Problems.ContainsByPredicate([](const FString& P) { return P.Contains(TEXT("clip")); }));
	TestEqual(TEXT("An incomplete set registers nothing: the built-in rows stay in use"), Rows.Num(), 0);
	TArray<FString> NoProblems;
	Defs.Pop();
	Keep[2]->Data = FCSStrikeMoveData::Defaults()[2];
	TestEqual(TEXT("A set missing a move registers nothing either"), FCSContentRegistry::BuildMoves(Defs, NoProblems).Num(), 0);
	TestTrue(TEXT("And says which move is missing"), NoProblems.Num() == 1 && NoProblems[0].Contains(FCSStrikeMoveData::Describe(ECSStrikeMove::WeaponBackhand)));
	return true;
}

#endif
