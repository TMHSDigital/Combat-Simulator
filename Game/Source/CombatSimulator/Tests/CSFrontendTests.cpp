// The front end's routes and the shared screen style (decision 0032, issue #217)
// (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.Frontend).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR

#include "../Content/CSChallengeDefinition.h"
#include "../Frontend/CSFrontend.h"
#include "../UI/CSStyle.h"
#include "UObject/StrongObjectPtr.h"

namespace CSFrontendTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSFrontendRoutesTest, "CombatSimulator.CS.Frontend.Routes", CSFrontendTests::TestFlags)
bool FCSFrontendRoutesTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("The sandbox opens on the training plane"), FCSFrontend::SandboxURL(), FString(TEXT("/Game/Maps/L_Plane")));
	TStrongObjectPtr<UCSChallengeDefinition> C(NewObject<UCSChallengeDefinition>(GetTransientPackage()));
	C->Id = TEXT("gym_run");
	C->SetupJson = TEXT("{\"version\":3,\"map\":\"L_MovementGym\",\"values\":{}}");
	const TArray<FString> Maps = {TEXT("/Game/Maps/L_Plane"), TEXT("/Game/Maps/L_MovementGym")};
	TestEqual(TEXT("A challenge opens its arena with its id"), FCSFrontend::ChallengeURL(*C, Maps), FString(TEXT("/Game/Maps/L_MovementGym?Challenge=gym_run")));
	C->SetupJson = TEXT("{\"version\":3,\"map\":\"L_Nowhere\",\"values\":{}}");
	TestEqual(TEXT("A challenge on a map that is not a run map goes nowhere"), FCSFrontend::ChallengeURL(*C, Maps), FString());
	C->SetupJson = TEXT("not json");
	TestEqual(TEXT("Nor does one whose setup does not read"), FCSFrontend::ChallengeURL(*C, Maps), FString());
	TestTrue(TEXT("A play-test skips the front end"), FCSFrontend::ShouldSkipFrontend(TEXT("-game -CSPlaytest=all")));
	TestTrue(TEXT("A capture skips it"), FCSFrontend::ShouldSkipFrontend(TEXT("-CSCapture=job.json")));
	TestTrue(TEXT("The start check skips it"), FCSFrontend::ShouldSkipFrontend(TEXT("-CSSmokeTest=r.txt")));
	TestFalse(TEXT("A player's game does not"), FCSFrontend::ShouldSkipFrontend(TEXT("")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSFrontendStyleTest, "CombatSimulator.CS.Frontend.StyleMatchesTheSite", CSFrontendTests::TestFlags)
bool FCSFrontendStyleTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("The accent is the dummy's orange, #E8904C"), FCSStyle::Accent().ToFColorSRGB(), FColor(0xE8, 0x90, 0x4C));
	TestEqual(TEXT("Panels are #171B1F"), FCSStyle::Panel().ToFColorSRGB(), FColor(0x17, 0x1B, 0x1F));
	TestEqual(TEXT("Text is #E6E9EC"), FCSStyle::Text().ToFColorSRGB(), FColor(0xE6, 0xE9, 0xEC));
	return true;
}

#endif
