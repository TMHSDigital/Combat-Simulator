#include "CSHitResolution.h"

FCSHitOutcome FCSHitResolution::Resolve(const FCSHitInput& In)
{
	FCSHitOutcome Out;
	const bool bRagdolls = In.Change.Size() >= In.RagdollThreshold;
	const float GuardWork = float((In.Full - In.Change).Size()) * In.BlockStaminaCost;
	if (In.State == ECSBodyState::Ragdoll)
	{
		// Fully simulated already: the physics engine has moved the bodies; adding the hit again would double it.
		return Out;
	}
	if (In.State == ECSBodyState::Recovering && !bRagdolls)
	{
		// Getting up: a hit below the threshold does nothing.
		return Out;
	}
	if (In.bBlocked && !bRagdolls)
	{
		// Held off: what got through still rocks the body, and the guard's work costs stamina.
		Out.Result = ECSContactResult::Blocked;
		Out.bApplyImpulse = !In.Change.IsNearlyZero();
		Out.bCountBlocked = true;
		Out.StaminaCost = GuardWork;
		return Out;
	}
	Out.Result = bRagdolls ? ECSContactResult::Ragdoll : ECSContactResult::Stagger;
	Out.bApplyImpulse = true;
	if (In.Absorbed > 0.f && In.bHasGuard)
	{
		// A guard took some of it: only one at the other height counts as a hit under the guard; one
		// at the right height broken by a big hit does not (issue #192). Getting up, it costs nothing.
		Out.bCountUnderGuard = !In.bBlocked;
		Out.StaminaCost = In.State == ECSBodyState::Recovering ? 0.f : GuardWork;
	}
	return Out;
}
