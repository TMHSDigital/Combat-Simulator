// Challenges, medals and the player profile (decision 0032)
// (run with: pwsh tools/ue/test.ps1 -Filter CombatSimulator.CS.Profile).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR

#include "../Content/CSChallengeDefinition.h"
#include "../Profile/CSProfile.h"
#include "../Run/CSRunSetup.h"
#include "../Run/CSRunStats.h"
#include "Engine/AssetManager.h"
#include "HAL/FileManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Guid.h"
#include "Misc/Paths.h"
#include "UObject/StrongObjectPtr.h"

namespace CSProfileTests
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	/** A save slot of the test's own, deleted when the test ends. */
	struct FTempSlot
	{
		FString Name = TEXT("CSTestProfile_") + FGuid::NewGuid().ToString(EGuidFormats::Digits);
		FString Path() const { return FPaths::ProjectSavedDir() / TEXT("SaveGames") / (Name + TEXT(".sav")); }
		~FTempSlot() { UGameplayStatics::DeleteGameInSlot(Name, 0); }
	};

	UCSChallengeDefinition* Challenge(ECSChallengeGoal Goal, int32 Count, float Silver, float Gold)
	{
		UCSChallengeDefinition* C = NewObject<UCSChallengeDefinition>(GetTransientPackage());
		C->Id = TEXT("test_challenge");
		C->Goal = Goal;
		C->GoalCount = Count;
		C->SilverSeconds = Silver;
		C->GoldSeconds = Gold;
		return C;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSProfileMedalTableTest, "CombatSimulator.CS.Profile.MedalForTable", CSProfileTests::TestFlags)
bool FCSProfileMedalTableTest::RunTest(const FString& Parameters)
{
	using namespace CSProfileTests;
	TStrongObjectPtr<UCSChallengeDefinition> C(Challenge(ECSChallengeGoal::Knockdowns, 3, 60.f, 30.f));
	FCSRunStats Stats;
	Stats.Dealt.Knockdowns = 3;
	Stats.Seconds = 45.f;
	TestEqual(TEXT("Goal met at 45 s: silver"), C->MedalFor(Stats, ECSRunEnd::KnockdownGoal), ECSMedal::Silver);
	Stats.Seconds = 25.f;
	TestEqual(TEXT("At 25 s: gold"), C->MedalFor(Stats, ECSRunEnd::KnockdownGoal), ECSMedal::Gold);
	Stats.Seconds = 90.f;
	TestEqual(TEXT("At 90 s: bronze"), C->MedalFor(Stats, ECSRunEnd::KnockdownGoal), ECSMedal::Bronze);
	Stats.Dealt.Knockdowns = 2;
	TestEqual(TEXT("Two of three knockdowns: none"), C->MedalFor(Stats, ECSRunEnd::TimeLimit), ECSMedal::None);

	TStrongObjectPtr<UCSChallengeDefinition> Survive(Challenge(ECSChallengeGoal::SurviveSeconds, 60, 0.f, 0.f));
	FCSRunStats Long;
	Long.Seconds = 60.f;
	TestEqual(TEXT("Survived the time: bronze"), Survive->MedalFor(Long, ECSRunEnd::TimeLimit), ECSMedal::Bronze);
	TestEqual(TEXT("Ended by hand: none"), Survive->MedalFor(Long, ECSRunEnd::Manual), ECSMedal::None);

	TStrongObjectPtr<UCSChallengeDefinition> Clean(Challenge(ECSChallengeGoal::NoKnockdownsTaken, 1, 0.f, 0.f));
	FCSRunStats Hurt;
	Hurt.Taken.Knockdowns = 1;
	TestEqual(TEXT("Knocked down once: none"), Clean->MedalFor(Hurt, ECSRunEnd::TimeLimit), ECSMedal::None);
	TestEqual(TEXT("Never down, run over by its time limit: bronze"), Clean->MedalFor(FCSRunStats(), ECSRunEnd::TimeLimit), ECSMedal::Bronze);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSProfileRecordTest, "CombatSimulator.CS.Profile.KeepsBestMedalAndUnlocks", CSProfileTests::TestFlags)
bool FCSProfileRecordTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<UCSProfile> P(NewObject<UCSProfile>());
	const FPrimaryAssetId Warehouse(TEXT("CSArena"), TEXT("warehouse"));
	const TSet<FPrimaryAssetId> Lockable = {Warehouse};
	TestFalse(TEXT("A reward is locked at first"), P->IsUnlocked(Warehouse, Lockable));
	TestTrue(TEXT("Silver changes the profile"), P->RecordMedal(TEXT("c1"), ECSMedal::Silver, {Warehouse}));
	TestEqual(TEXT("Silver kept"), P->GetMedal(TEXT("c1")), ECSMedal::Silver);
	TestTrue(TEXT("The reward unlocks"), P->IsUnlocked(Warehouse, Lockable));
	TestFalse(TEXT("A bronze later changes nothing"), P->RecordMedal(TEXT("c1"), ECSMedal::Bronze, {Warehouse}));
	TestEqual(TEXT("Silver still"), P->GetMedal(TEXT("c1")), ECSMedal::Silver);
	TestTrue(TEXT("Gold improves it"), P->RecordMedal(TEXT("c1"), ECSMedal::Gold, {Warehouse}));
	TestEqual(TEXT("Gold kept"), P->GetMedal(TEXT("c1")), ECSMedal::Gold);
	TestFalse(TEXT("No medal unlocks nothing"), P->RecordMedal(TEXT("c2"), ECSMedal::None, {FPrimaryAssetId(TEXT("CSArena"), TEXT("lot"))}));
	// Decision 0032: today's content is not a reward of any challenge, so it is free.
	TestTrue(TEXT("Content no challenge rewards is free"), P->IsUnlocked(FPrimaryAssetId(TEXT("CSWeapon"), TEXT("rusty_pipe")), Lockable));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSProfileFileTest, "CombatSimulator.CS.Profile.FileIsNeverWrittenOverWhenUnreadable", CSProfileTests::TestFlags)
bool FCSProfileFileTest::RunTest(const FString& Parameters)
{
	using namespace CSProfileTests;
	{
		FTempSlot Slot;
		bool bReadOnly = true;
		FString Note;
		UCSProfile* Fresh = FCSProfileStore::Load(Slot.Name, bReadOnly, Note);
		TestNotNull(TEXT("No file: a new profile"), Fresh);
		TestFalse(TEXT("Writable"), bReadOnly);
		Fresh->RecordMedal(TEXT("c1"), ECSMedal::Bronze, {});
		TestTrue(TEXT("Saved"), FCSProfileStore::Save(Fresh, Slot.Name, bReadOnly));
		UCSProfile* Again = FCSProfileStore::Load(Slot.Name, bReadOnly, Note);
		TestTrue(TEXT("Read back"), Again && Again->GetMedal(TEXT("c1")) == ECSMedal::Bronze && !bReadOnly);
	}
	{
		FTempSlot Slot;
		UCSProfile* Newer = NewObject<UCSProfile>();
		Newer->Version = UCSProfile::CurrentVersion + 1;
		UGameplayStatics::SaveGameToSlot(Newer, Slot.Name, 0);
		const int64 SizeBefore = IFileManager::Get().FileSize(*Slot.Path());
		bool bReadOnly = false;
		FString Note;
		UCSProfile* Read = FCSProfileStore::Load(Slot.Name, bReadOnly, Note);
		TestTrue(TEXT("A newer profile is read but read-only"), Read != nullptr && bReadOnly);
		TestFalse(TEXT("With a note for the log"), Note.IsEmpty());
		Read->RecordMedal(TEXT("c1"), ECSMedal::Gold, {});
		TestFalse(TEXT("And never written over"), FCSProfileStore::Save(Read, Slot.Name, bReadOnly));
		TestEqual(TEXT("The file is unchanged"), IFileManager::Get().FileSize(*Slot.Path()), SizeBefore);
	}
	{
		FTempSlot Slot;
		FFileHelper::SaveStringToFile(TEXT("not a save game"), *Slot.Path());
		bool bReadOnly = false;
		FString Note;
		UCSProfile* Read = FCSProfileStore::Load(Slot.Name, bReadOnly, Note);
		TestTrue(TEXT("A broken file gives a new profile, read-only"), Read != nullptr && bReadOnly);
		FString Text;
		FFileHelper::LoadFileToString(Text, *Slot.Path());
		TestEqual(TEXT("The broken file is kept as it was"), Text, FString(TEXT("not a save game")));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSProfileScriptedTest, "CombatSimulator.CS.Profile.ScriptedRunsNeverUseTheFile", CSProfileTests::TestFlags)
bool FCSProfileScriptedTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("A player's game uses the profile file"), FCSProfileStore::ShouldUseFile(TEXT("/Game/Maps/L_Plane"), false));
	TestFalse(TEXT("Not a play-test"), FCSProfileStore::ShouldUseFile(TEXT("/Game/Maps/L_Plane -game -CSPlaytest=all"), false));
	TestFalse(TEXT("Not a capture"), FCSProfileStore::ShouldUseFile(TEXT("-game -CSCapture=job.json"), false));
	TestFalse(TEXT("Not the release start check"), FCSProfileStore::ShouldUseFile(TEXT("-CSSmokeTest=result.txt"), false));
	TestFalse(TEXT("Not automation tests"), FCSProfileStore::ShouldUseFile(TEXT(""), true));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCSProfileFirstStepsTest, "CombatSimulator.CS.Profile.FirstChallengeAsset", CSProfileTests::TestFlags)
bool FCSProfileFirstStepsTest::RunTest(const FString& Parameters)
{
	const FSoftObjectPath Path = UAssetManager::Get().GetPrimaryAssetPath(FPrimaryAssetId(UCSChallengeDefinition::AssetType, TEXT("first_steps")));
	const UCSChallengeDefinition* First = Cast<UCSChallengeDefinition>(Path.TryLoad());
	if (!TestNotNull(TEXT("The first challenge exists"), First))
	{
		return true;
	}
	FCSRunSetup Setup;
	TArray<FString> Notes;
	TestTrue(TEXT("Its setup reads"), First->ReadSetup(Setup, Notes));
	TestEqual(TEXT("On the training plane"), Setup.Map, FString(TEXT("L_Plane")));
	TestEqual(TEXT("One standing dummy"), Setup.Dummies, 1);
	TestEqual(TEXT("Goal: three knockdowns"), First->GoalCount, 3);
	TestEqual(TEXT("It unlocks nothing"), First->Unlocks.Num(), 0);
	return true;
}

#endif
