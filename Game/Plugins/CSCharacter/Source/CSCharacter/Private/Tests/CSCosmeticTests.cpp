// Looks (decision 0034): pieces follow the body and never change combat
// (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.Look).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "CSCharacter.h"
#include "CSCosmeticSet.h"
#include "CSMoveSim.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"

namespace CSCosmeticTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	int32 MeshComponents(const ACSCharacter& Character)
	{
		TArray<USkeletalMeshComponent*> Found;
		Character.GetComponents<USkeletalMeshComponent>(Found);
		return Found.Num();
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSLookPiecesTest, "CombatSimulator.CS.Look.PiecesFollowTheBodyWithoutCollision", CSCosmeticTests::TestFlags)
bool FCSLookPiecesTest::RunTest(const FString& Parameters)
{
	using namespace CSCosmeticTests;
	CSTestSupport::FMoveSim Sim;
	if (!Sim.Init(*this, 1.f / 60.f, CSTestSupport::NewTuning()))
	{
		return false;
	}
	ACSCharacter* Character = Sim.Character;
	USkeletalMesh* Piece = LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/EngineMeshes/SkeletalCube.SkeletalCube"));
	if (!TestNotNull(TEXT("An engine skeletal mesh to wear"), Piece))
	{
		return false;
	}
	UCSCosmeticSet* Look = NewObject<UCSCosmeticSet>(GetTransientPackage());
	Look->Id = TEXT("test_look");
	Look->Pieces.Add(Piece);

	const int32 Before = MeshComponents(*Character);
	Character->ApplyLook(Look);
	TestEqual(TEXT("The look adds one component per piece"), MeshComponents(*Character), Before + 1);
	if (TestEqual(TEXT("And keeps it"), Character->GetLookPieces().Num(), 1))
	{
		const USkeletalMeshComponent* Worn = Character->GetLookPieces()[0];
		TestTrue(TEXT("It follows the body (leader pose)"), Worn->LeaderPoseComponent.Get() == Character->GetMesh());
		TestEqual(TEXT("It never collides"), Worn->GetCollisionEnabled(), ECollisionEnabled::NoCollision);
		TestFalse(TEXT("It is never simulated"), Worn->IsSimulatingPhysics());
		TestTrue(TEXT("It wears the piece"), Worn->GetSkeletalMeshAsset() == Piece);
	}
	Character->ApplyLook(Look);
	TestEqual(TEXT("Wearing it again replaces it, it does not add a second"), MeshComponents(*Character), Before + 1);
	Character->ApplyLook(nullptr);
	TestEqual(TEXT("No look removes the pieces"), MeshComponents(*Character), Before);
	TestEqual(TEXT("And forgets them"), Character->GetLookPieces().Num(), 0);
	return true;
}

#endif
