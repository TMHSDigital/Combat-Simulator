#include "CSChallengeDefinition.h"

#include "../Run/CSRunSetup.h"
#include "../Run/CSRunStats.h"

const FPrimaryAssetType UCSChallengeDefinition::AssetType(TEXT("CSChallenge"));

ECSMedal UCSChallengeDefinition::MedalFor(const FCSRunStats& Stats, ECSRunEnd End) const
{
	bool bMet = false;
	switch (Goal)
	{
	case ECSChallengeGoal::Knockdowns:
		bMet = Stats.Dealt.Knockdowns >= GoalCount;
		break;
	case ECSChallengeGoal::SurviveSeconds:
		bMet = End != ECSRunEnd::Manual && Stats.Seconds >= float(GoalCount);
		break;
	case ECSChallengeGoal::LandStrikes:
		bMet = Stats.PunchesLanded >= GoalCount;
		break;
	case ECSChallengeGoal::NoKnockdownsTaken:
		bMet = (End == ECSRunEnd::TimeLimit || End == ECSRunEnd::KnockdownGoal) && Stats.Taken.Knockdowns == 0;
		break;
	}
	if (!bMet)
	{
		return ECSMedal::None;
	}
	if (GoldSeconds > 0.f && Stats.Seconds <= GoldSeconds)
	{
		return ECSMedal::Gold;
	}
	if (SilverSeconds > 0.f && Stats.Seconds <= SilverSeconds)
	{
		return ECSMedal::Silver;
	}
	return ECSMedal::Bronze;
}

bool UCSChallengeDefinition::ReadSetup(FCSRunSetup& OutSetup, TArray<FString>& OutNotes) const
{
	return FCSRunSetup::FromJson(SetupJson, OutSetup, OutNotes);
}
