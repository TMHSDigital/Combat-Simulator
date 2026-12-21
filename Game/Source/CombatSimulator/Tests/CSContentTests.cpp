// Content as data (decision 0032): the definitions the game reads through the content registry
// (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.Content).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR

#include "../Content/CSContentSubsystem.h"
#include "CSWeapon.h"
#include "CSWeaponDefinition.h"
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

#endif
