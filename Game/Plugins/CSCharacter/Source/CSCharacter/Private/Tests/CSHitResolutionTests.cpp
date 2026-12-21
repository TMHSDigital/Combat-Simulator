// What a hit does, decided apart from the physics (issue #180)
// (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.HitResolution).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "CSHitResolution.h"

namespace CSHitResolutionTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	/** A hit of Full cm/s the guard took Absorbed of, against a threshold of 500 and a cost of 0.01 per cm/s. */
	FCSHitInput Hit(float Full, float Absorbed, bool bBlocked, ECSBodyState State = ECSBodyState::Normal)
	{
		FCSHitInput In;
		In.Full = FVector(Full, 0.f, 0.f);
		In.Change = In.Full * (1.f - Absorbed);
		In.Absorbed = Absorbed;
		In.bBlocked = bBlocked;
		In.bHasGuard = true;
		In.State = State;
		In.RagdollThreshold = 500.f;
		In.BlockStaminaCost = 0.01f;
		return In;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSHitResolutionTableTest, "CombatSimulator.CS.HitResolution.Table", CSHitResolutionTests::TestFlags)
bool FCSHitResolutionTableTest::RunTest(const FString& Parameters)
{
	using namespace CSHitResolutionTests;
	const FCSHitOutcome Down = FCSHitResolution::Resolve(Hit(900.f, 0.f, false, ECSBodyState::Ragdoll));
	TestEqual(TEXT("A ragdoll ignores a hit"), Down.Result, ECSContactResult::Ignored);
	TestFalse(TEXT("And is not pushed again"), Down.bApplyImpulse);

	const FCSHitOutcome GettingUp = FCSHitResolution::Resolve(Hit(300.f, 0.f, false, ECSBodyState::Recovering));
	TestEqual(TEXT("Getting up, a small hit is ignored"), GettingUp.Result, ECSContactResult::Ignored);
	TestEqual(TEXT("Getting up, a big hit knocks down again"), FCSHitResolution::Resolve(Hit(900.f, 0.f, false, ECSBodyState::Recovering)).Result, ECSContactResult::Ragdoll);

	const FCSHitOutcome Blocked = FCSHitResolution::Resolve(Hit(1000.f, 0.8f, true));
	TestEqual(TEXT("A guarded hit below the threshold is blocked"), Blocked.Result, ECSContactResult::Blocked);
	TestTrue(TEXT("Counted as blocked"), Blocked.bCountBlocked);
	TestNearlyEqual(TEXT("Its stamina: what the guard took times the cost"), Blocked.StaminaCost, 8.f, 1e-3f);
	TestTrue(TEXT("What got through still rocks the body"), Blocked.bApplyImpulse);

	const FCSHitOutcome Broken = FCSHitResolution::Resolve(Hit(1500.f, 0.5f, true));
	TestEqual(TEXT("A guarded hit above the threshold knocks down"), Broken.Result, ECSContactResult::Ragdoll);
	TestFalse(TEXT("It is not under the guard (issue #192)"), Broken.bCountUnderGuard);
	TestFalse(TEXT("Nor blocked"), Broken.bCountBlocked);
	TestNearlyEqual(TEXT("The guard's work still costs stamina"), Broken.StaminaCost, 7.5f, 1e-3f);

	const FCSHitOutcome Under = FCSHitResolution::Resolve(Hit(600.f, 0.3f, false));
	TestEqual(TEXT("A hit at the other height staggers"), Under.Result, ECSContactResult::Stagger);
	TestTrue(TEXT("And is under the guard"), Under.bCountUnderGuard);

	FCSHitInput Open = Hit(400.f, 0.f, false);
	Open.bHasGuard = false;
	const FCSHitOutcome Plain = FCSHitResolution::Resolve(Open);
	TestEqual(TEXT("No guard, a small hit staggers"), Plain.Result, ECSContactResult::Stagger);
	TestEqual(TEXT("And costs no stamina"), Plain.StaminaCost, 0.f);
	return true;
}

#endif
