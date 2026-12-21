#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CSFrontend.generated.h"

class UCSChallengeDefinition;

/** Where the front end sends the player (decision 0032): pure, so the routes can be tested. */
struct COMBATSIMULATOR_API FCSFrontend
{
	/** The sandbox opens on the training plane. */
	static FString SandboxURL();

	/**
	 * The map of Challenge's arena with the challenge named in the options ("?Challenge=first_steps"),
	 * found among RunMapPackages (long package names); empty when its setup does not read or its map
	 * is not a run map.
	 */
	static FString ChallengeURL(const UCSChallengeDefinition& Challenge, const TArray<FString>& RunMapPackages);

	/** A scripted run (play-test, capture, start check) opens its own map, never the front end. */
	static bool ShouldSkipFrontend(const TCHAR* CommandLine);
};

/** The front end's game mode: the title screen's actions (the screens themselves come in Phase 1). */
UCLASS()
class COMBATSIMULATOR_API ACSFrontendGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	void StartSandbox();
	void StartChallenge(FName ChallengeId);
	void Quit();
};
