#pragma once

#include "CoreMinimal.h"
#include "CSPhysicsBodyComponent.h"

/** What a contact brings to the decision (UCSPhysicsBodyComponent::ReceiveContact fills it in). */
struct CSCHARACTER_API FCSHitInput
{
	/** The velocity change the hit carries before any guard, cm/s. */
	FVector Full = FVector::ZeroVector;
	/** What is left of it after the guard took its share. */
	FVector Change = FVector::ZeroVector;
	/** The share the guard took, 0 to 1. */
	float Absorbed = 0.f;
	/** The hit came from in front at the height the raised guard covers (decision 0026). */
	bool bBlocked = false;
	bool bHasGuard = false;
	/** The body's state before the hit. */
	ECSBodyState State = ECSBodyState::Normal;
	float RagdollThreshold = 0.f;
	float BlockStaminaCost = 0.f;
};

/** What the contact does. */
struct CSCHARACTER_API FCSHitOutcome
{
	ECSContactResult Result = ECSContactResult::Ignored;
	/** Push the body by Change (times its mass). */
	bool bApplyImpulse = false;
	/** Stamina the guard costs, 0 for none. */
	float StaminaCost = 0.f;
	bool bCountBlocked = false;
	bool bCountUnderGuard = false;
};

/**
 * What a hit does to a body, decided apart from the physics that carries it out (issue #180): a
 * ragdoll ignores it, a body getting up ignores a small one, a guard holds a hit at its height off
 * unless it is big enough to knock the body down, and the guard's work costs stamina. The weapon
 * damage profiles of Phase 4 extend the input here.
 */
struct CSCHARACTER_API FCSHitResolution
{
	static FCSHitOutcome Resolve(const FCSHitInput& In);
};
