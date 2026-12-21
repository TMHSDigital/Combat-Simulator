#include "CSFrontend.h"

#include "../CombatSimulator.h"

#include "../CSGameMode.h"
#include "../Content/CSChallengeDefinition.h"
#include "../Content/CSContentSubsystem.h"
#include "../Run/CSRunSetup.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/PackageName.h"

FString FCSFrontend::SandboxURL()
{
	return TEXT("/Game/Maps/L_Plane");
}

FString FCSFrontend::ChallengeURL(const UCSChallengeDefinition& Challenge, const TArray<FString>& RunMapPackages)
{
	FCSRunSetup Setup;
	TArray<FString> Notes;
	if (!Challenge.ReadSetup(Setup, Notes))
	{
		return FString();
	}
	for (const FString& Package : RunMapPackages)
	{
		if (FPackageName::GetShortName(Package) == Setup.Map)
		{
			return Package + TEXT("?Challenge=") + Challenge.Id.ToString();
		}
	}
	return FString();
}

bool FCSFrontend::ShouldSkipFrontend(const TCHAR* CommandLine)
{
	return FCString::Strifind(CommandLine, TEXT("CSPlaytest=")) || FCString::Strifind(CommandLine, TEXT("CSCapture="))
		|| FCString::Strifind(CommandLine, TEXT("CSSmokeTest="));
}

void ACSFrontendGameMode::StartSandbox()
{
	UGameplayStatics::OpenLevel(this, FName(*FCSFrontend::SandboxURL()));
}

void ACSFrontendGameMode::StartChallenge(FName ChallengeId)
{
	const UCSContentSubsystem* Content = UCSContentSubsystem::Get(this);
	if (!Content)
	{
		return;
	}
	TArray<FString> Maps = Content->GetArenaMapPackages();
	for (const UCSChallengeDefinition* Challenge : Content->GetChallenges())
	{
		if (Challenge->Id == ChallengeId)
		{
			const FString URL = FCSFrontend::ChallengeURL(*Challenge, Maps);
			if (URL.IsEmpty())
			{
				UE_LOG(LogCombatSimulator, Error, TEXT("Front end: challenge %s has no arena to open."), *ChallengeId.ToString());
			}
			else
			{
				FString Map;
				FString Options;
				URL.Split(TEXT("?"), &Map, &Options);
				UGameplayStatics::OpenLevel(this, FName(*Map), true, Options);
			}
			return;
		}
	}
	UE_LOG(LogCombatSimulator, Error, TEXT("Front end: there is no challenge %s."), *ChallengeId.ToString());
}

void ACSFrontendGameMode::Quit()
{
	UKismetSystemLibrary::QuitGame(this, GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr, EQuitPreference::Quit, false);
}
