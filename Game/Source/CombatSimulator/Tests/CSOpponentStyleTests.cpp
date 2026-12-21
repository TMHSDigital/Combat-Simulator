// Opponent styles (decision 0032, issue #176): the opponent's numbers come from a style asset, and the
// controller fights in any character it possesses (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.Opponent).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR

#include "../Opponent/CSOpponentController.h"
#include "../Opponent/CSOpponentStyle.h"
#include "CSCharacter.h"
#include "CSPlayTestRig.h"
#include "Engine/AssetManager.h"
#include "Engine/World.h"
#include "UObject/StrongObjectPtr.h"

namespace CSOpponentStyleTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSOpponentStandardStyleTest, "CombatSimulator.CS.Opponent.StandardStyleMatchesDefaults", CSOpponentStyleTests::TestFlags)
bool FCSOpponentStandardStyleTest::RunTest(const FString& Parameters)
{
	const FCSOpponentTuning Defaults;
	const ACSOpponentController* Cdo = GetDefault<ACSOpponentController>();
	TestEqual(TEXT("Default tuning: attack distance as the controller's"), Defaults.AttackDistance, Cdo->AttackDistance);
	TestEqual(TEXT("Default tuning: fight range"), Defaults.FightRange, Cdo->FightRange);
	TestEqual(TEXT("Default tuning: wait distance"), Defaults.WaitDistance, Cdo->WaitDistance);
	TestEqual(TEXT("Default tuning: the pattern has the controller's attacks"), Defaults.Pattern.Num(), ACSOpponentController::DefaultPattern().Num());

	const FSoftObjectPath Path = UAssetManager::Get().GetPrimaryAssetPath(FPrimaryAssetId(UCSOpponentStyle::AssetType, TEXT("standard")));
	const UCSOpponentStyle* Standard = Cast<UCSOpponentStyle>(Path.TryLoad());
	if (TestNotNull(TEXT("The standard style asset exists"), Standard))
	{
		TestTrue(TEXT("Its tuning is the default tuning"), FCSOpponentTuning::StaticStruct()->CompareScriptStruct(&Standard->Tuning, &Defaults, 0));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSOpponentControlsAPlainCharacterTest, "CombatSimulator.CS.Opponent.ReadsItsStyleAndControlsAPlainCharacter", CSOpponentStyleTests::TestFlags)
bool FCSOpponentControlsAPlainCharacterTest::RunTest(const FString& Parameters)
{
	using namespace CSPlayRig;
	StartPlay(this, PlaneMap, 1.0f);
	struct FRun
	{
		TWeakObjectPtr<ACSOpponentController> Controller;
		TStrongObjectPtr<UCSOpponentStyle> Style;
		double Since = 0.0;
	};
	TSharedRef<FRun> Run = MakeShared<FRun>();
	ADD_LATENT_AUTOMATION_COMMAND(FFunctionLatentCommand([this, Run]()
	{
		UWorld* World = PlayWorld();
		ACSCharacter* Player = PlayerCharacter(World);
		if (!TestNotNull(TEXT("A player"), Player))
		{
			return true;
		}
		if (!Run->Controller.IsValid())
		{
			// A plain character (not a dummy) 6 m in front of the player, possessed by an opponent controller.
			const FVector At = Player->GetActorLocation() + Player->GetActorForwardVector() * 600.f;
			FActorSpawnParameters Params;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
			ACSCharacter* Fighter = World->SpawnActor<ACSCharacter>(Player->GetClass(), At, (-Player->GetActorForwardVector()).Rotation(), Params);
			ACSOpponentController* Controller = World->SpawnActor<ACSOpponentController>();
			if (!TestNotNull(TEXT("A fighter"), Fighter) || !TestNotNull(TEXT("A controller"), Controller))
			{
				return true;
			}
			Run->Style.Reset(NewObject<UCSOpponentStyle>(GetTransientPackage()));
			Run->Style->Id = TEXT("test_far");
			Run->Style->Tuning.AttackDistance = 300.f;
			Controller->Style = Run->Style.Get();
			Controller->Possess(Fighter);
			TestEqual(TEXT("Possessing copies the style's attack distance"), Controller->AttackDistance, 300.f);
			Run->Controller = Controller;
			Run->Since = World->GetTimeSeconds();
			return false;
		}
		if (World->GetTimeSeconds() - Run->Since < 2.0)
		{
			return false;
		}
		TestTrue(TEXT("Within 2 s it is fighting the player, not standing"), Run->Controller->GetOpponentState() != ECSOpponentState::Idle);
		return true;
	}));
	EndPlay();
	return true;
}

#endif
