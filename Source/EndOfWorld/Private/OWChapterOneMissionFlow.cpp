#include "OWChapterOneMissionFlow.h"
#include "OWCampaignDirector.h"
#include "OWMissionObjectiveTrigger.h"
#include "OWEncounterDirector.h"
#include "OWInvasionCarrierBoss.h"
#include "OWCivilianRescueObjective.h"
#include "OWLethalAssemblyObjective.h"
#include "OWHoldTheLineObjective.h"
#include "OWChapterOneBriefingSequence.h"
#include "OWHelicopterFireSupportObjective.h"
#include "OWArmoredConvoyObjective.h"
#include "OWCarrierApproachObjective.h"
#include "OWPlayerCharacter.h"
#include "Kismet/GameplayStatics.h"
AOWChapterOneMissionFlow::AOWChapterOneMissionFlow() { PrimaryActorTick.bCanEverTick = false; }
void AOWChapterOneMissionFlow::BeginPlay()
{
    Super::BeginPlay();
    for (FOWChapterOneMissionStage& Stage : Stages)
    {
        if (IsValid(Stage.ObjectiveTrigger))
        {
            Stage.ObjectiveTrigger->OnObjectiveTriggered.AddDynamic(this, &AOWChapterOneMissionFlow::HandleObjectiveTriggered);
            Stage.ObjectiveTrigger->SetTriggerEnabled(false);
        }
        if (IsValid(Stage.Encounter)) Stage.Encounter->OnEncounterCompletedNative.AddDynamic(this, &AOWChapterOneMissionFlow::HandleEncounterCompleted);
        if (IsValid(Stage.CarrierBoss)) Stage.CarrierBoss->OnCarrierBossDefeatedNative.AddDynamic(this, &AOWChapterOneMissionFlow::HandleCarrierBossDefeated);
        if (IsValid(Stage.CivilianRescue)) Stage.CivilianRescue->OnRescueCompleted.AddDynamic(this, &AOWChapterOneMissionFlow::HandleCivilianRescueCompleted);
        if (IsValid(Stage.SquadAssembly)) Stage.SquadAssembly->OnAssemblyCompleted.AddDynamic(this, &AOWChapterOneMissionFlow::HandleSquadAssemblyCompleted);
        if (IsValid(Stage.HoldTheLine)) Stage.HoldTheLine->OnDefenseCompleted.AddDynamic(this, &AOWChapterOneMissionFlow::HandleHoldTheLineCompleted);
        if (IsValid(Stage.MarshallBriefing)) Stage.MarshallBriefing->OnBriefingCompleted.AddDynamic(this, &AOWChapterOneMissionFlow::HandleMarshallBriefingCompleted);
        if (IsValid(Stage.HelicopterFireSupport)) Stage.HelicopterFireSupport->OnSupportRunCompleted.AddDynamic(this, &AOWChapterOneMissionFlow::HandleHelicopterSupportCompleted);
        if (IsValid(Stage.ArmoredConvoy)) Stage.ArmoredConvoy->OnConvoyRouteCompleted.AddDynamic(this, &AOWChapterOneMissionFlow::HandleArmoredConvoyCompleted);
        if (IsValid(Stage.CarrierApproach)) Stage.CarrierApproach->OnApproachCompleted.AddDynamic(this, &AOWChapterOneMissionFlow::HandleCarrierApproachCompleted);
    }
    if (bStartAutomatically && !StartChapterOne())
    {
        UE_LOG(LogTemp, Error, TEXT("Chapter 1 mission flow was configured for automatic start but could not start."));
    }
}

bool AOWChapterOneMissionFlow::ConfigureOpeningCityInvasion(
    AOWCampaignDirector* InCampaignDirector,
    AOWMissionObjectiveTrigger* InObjectiveTrigger,
    AOWEncounterDirector* InOpeningEncounter)
{
    if (!IsValid(InCampaignDirector) || !IsValid(InObjectiveTrigger) || !IsValid(InOpeningEncounter) || bFlowStarted)
    {
        return false;
    }

    CampaignDirector = InCampaignDirector;
    Stages.Reset();

    FOWChapterOneMissionStage OpeningStage;
    OpeningStage.BeatId = TEXT("CityInvasion");
    OpeningStage.ObjectiveTrigger = InObjectiveTrigger;
    OpeningStage.Encounter = InOpeningEncounter;
    OpeningStage.ObjectiveText = FText::FromString(TEXT("Push through the first Supreme assault"));
    OpeningStage.StoryPurpose = FText::FromString(TEXT("The invasion force has cut off the street. Clear a path before reaching the trapped civilians."));
    OpeningStage.SuccessConsequence = FText::FromString(TEXT("The first Supreme assault is broken and the route to the transit rescue zone opens."));
    OpeningStage.FailureConsequence = FText::FromString(TEXT("If the squad is overwhelmed, regroup behind the street barricades and re-engage; civilians remain exposed."));
    OpeningStage.ExperienceReward = 150;
    OpeningStage.bCompleteOnTrigger = false;
    Stages.Add(OpeningStage);
    bStartAutomatically = true;
    return true;
}
bool AOWChapterOneMissionFlow::ConfigureCivilianRescueStage(AOWMissionObjectiveTrigger* InTrigger, AOWCivilianRescueObjective* InRescueObjective)
{
    if (!IsValid(InTrigger) || !IsValid(InRescueObjective) || bFlowStarted || Stages.Num() != 1 ||
        Stages[0].BeatId != FName(TEXT("CityInvasion"))) return false;
    FOWChapterOneMissionStage RescueStage;
    RescueStage.BeatId = TEXT("CivilianRescue");
    RescueStage.ObjectiveTrigger = InTrigger;
    RescueStage.CivilianRescue = InRescueObjective;
    RescueStage.ObjectiveText = FText::FromString(TEXT("Rescue the civilians trapped near the transit route"));
    RescueStage.StoryPurpose = FText::FromString(TEXT("The first assault is cleared, but civilians remain stranded in the exposed transit corridor."));
    RescueStage.SuccessConsequence = FText::FromString(TEXT("The rescued civilians reach cover and the route is clear for LETHAL to regroup."));
    RescueStage.FailureConsequence = FText::FromString(TEXT("The rescue route remains exposed until the remaining civilians are brought to safety."));
    RescueStage.ExperienceReward = 200;
    RescueStage.bCompleteOnTrigger = false;
    Stages.Add(RescueStage);
    return true;
}

bool AOWChapterOneMissionFlow::ConfigureLethalAssemblyStage(AOWMissionObjectiveTrigger* InTrigger, AOWLethalAssemblyObjective* InAssemblyObjective)
{
    if (!IsValid(InTrigger) || !IsValid(InAssemblyObjective) || bFlowStarted || Stages.Num() != 2 ||
        Stages[1].BeatId != FName(TEXT("CivilianRescue"))) return false;
    FOWChapterOneMissionStage AssemblyStage;
    AssemblyStage.BeatId = TEXT("LethalAssembles");
    AssemblyStage.ObjectiveTrigger = InTrigger;
    AssemblyStage.SquadAssembly = InAssemblyObjective;
    AssemblyStage.ObjectiveText = FText::FromString(TEXT("Rally Andre, Marcello, Hank and Sofia at the transit extraction point"));
    AssemblyStage.StoryPurpose = FText::FromString(TEXT("The civilians are safe, but Mike cannot hold the withdrawal route alone. The LETHAL fireteam must regroup before the next Supreme push."));
    AssemblyStage.SuccessConsequence = FText::FromString(TEXT("The four field operators regroup with Mike and resume autonomous squad support."));
    AssemblyStage.FailureConsequence = FText::FromString(TEXT("The team remains scattered and the transit route is vulnerable until all four operators reach the rally point."));
    AssemblyStage.ExperienceReward = 250;
    AssemblyStage.bCompleteOnTrigger = false;
    Stages.Add(AssemblyStage);
    return true;
}

bool AOWChapterOneMissionFlow::ConfigureHoldTheLineStage(AOWMissionObjectiveTrigger* InTrigger, AOWHoldTheLineObjective* InDefenseObjective)
{
    if (!IsValid(InTrigger) || !IsValid(InDefenseObjective) || bFlowStarted || Stages.Num() != 3 ||
        Stages[2].BeatId != FName(TEXT("LethalAssembles"))) return false;
    FOWChapterOneMissionStage DefenseStage;
    DefenseStage.BeatId = TEXT("HoldTheLine");
    DefenseStage.ObjectiveTrigger = InTrigger;
    DefenseStage.HoldTheLine = InDefenseObjective;
    DefenseStage.ObjectiveText = FText::FromString(TEXT("Hold the evacuation corridor until the civilians can be moved"));
    DefenseStage.StoryPurpose = FText::FromString(TEXT("Supreme troops are pressing toward the transit route and will cut off the rescued civilians unless the corridor remains secure."));
    DefenseStage.SuccessConsequence = FText::FromString(TEXT("The immediate assault is contained long enough for the evacuation route to remain open."));
    DefenseStage.FailureConsequence = FText::FromString(TEXT("If the perimeter is overrun, the defense clock stalls until LETHAL clears the attackers from the corridor."));
    DefenseStage.ExperienceReward = 300;
    DefenseStage.bCompleteOnTrigger = false;
    Stages.Add(DefenseStage);
    return true;
}

bool AOWChapterOneMissionFlow::ConfigureMarshallBriefingStage(AOWMissionObjectiveTrigger* InTrigger, AOWChapterOneBriefingSequence* InBriefingSequence)
{
    if (!IsValid(InTrigger) || !IsValid(InBriefingSequence) || bFlowStarted || Stages.Num() != 4 ||
        Stages[3].BeatId != FName(TEXT("HoldTheLine"))) return false;
    FOWChapterOneMissionStage BriefingStage;
    BriefingStage.BeatId = TEXT("ReachMarshall");
    BriefingStage.ObjectiveTrigger = InTrigger;
    BriefingStage.MarshallBriefing = InBriefingSequence;
    BriefingStage.ObjectiveText = FText::FromString(TEXT("Reach Captain Marshall's command position"));
    BriefingStage.StoryPurpose = FText::FromString(TEXT("The evacuation corridor is secure for now. Mike needs Marshall's wider battlefield picture and the next operational assignment."));
    BriefingStage.SuccessConsequence = FText::FromString(TEXT("Marshall receives the field report, briefs LETHAL, and directs the team toward the next operation."));
    BriefingStage.FailureConsequence = FText::FromString(TEXT("Until Mike reaches command, LETHAL has no coordinated route or reliable picture of the wider assault."));
    BriefingStage.ExperienceReward = 200;
    BriefingStage.bCompleteOnTrigger = false;
    Stages.Add(BriefingStage);
    return true;
}

bool AOWChapterOneMissionFlow::ConfigureArmoredConvoyStage(AOWMissionObjectiveTrigger* InTrigger, AOWArmoredConvoyObjective* InConvoyObjective)
{
    if (!IsValid(InTrigger) || !IsValid(InConvoyObjective) || bFlowStarted || Stages.Num() != 6 ||
        Stages[5].BeatId != FName(TEXT("HelicopterFireSupport"))) return false;
    FOWChapterOneMissionStage ConvoyStage;
    ConvoyStage.BeatId = TEXT("ArmoredConvoy");
    ConvoyStage.ObjectiveTrigger = InTrigger;
    ConvoyStage.ArmoredConvoy = InConvoyObjective;
    ConvoyStage.ObjectiveText = FText::FromString(TEXT("Escort the armored convoy through the ambush corridor"));
    ConvoyStage.StoryPurpose = FText::FromString(TEXT("The helicopter route is clear, but the ground evacuation convoy is pinned down by Supreme war machines and aerial attackers."));
    ConvoyStage.SuccessConsequence = FText::FromString(TEXT("The convoy reaches the far checkpoint and the surviving vehicles clear the ambush corridor."));
    ConvoyStage.FailureConsequence = FText::FromString(TEXT("The convoy holds position at each blocked checkpoint until LETHAL destroys the assigned ground and air threats."));
    ConvoyStage.ExperienceReward = 400;
    ConvoyStage.bCompleteOnTrigger = false;
    Stages.Add(ConvoyStage);
    return true;
}

bool AOWChapterOneMissionFlow::ConfigureCarrierApproachStage(AOWMissionObjectiveTrigger* InTrigger, AOWCarrierApproachObjective* InApproachObjective)
{
    if (!IsValid(InTrigger) || !IsValid(InApproachObjective) || bFlowStarted || Stages.Num() != 7 ||
        Stages[6].BeatId != FName(TEXT("ArmoredConvoy"))) return false;
    FOWChapterOneMissionStage ApproachStage;
    ApproachStage.BeatId = TEXT("CarrierApproach");
    ApproachStage.ObjectiveTrigger = InTrigger;
    ApproachStage.CarrierApproach = InApproachObjective;
    ApproachStage.ObjectiveText = FText::FromString(TEXT("Advance to the invasion carrier and eliminate its forward guard force"));
    ApproachStage.StoryPurpose = FText::FromString(TEXT("The armored convoy has broken through the ambush corridor. The carrier is still supporting the invasion; LETHAL must reach its forward approach zone and clear the defenders."));
    ApproachStage.SuccessConsequence = FText::FromString(TEXT("The forward guard force is defeated and Mike reaches the carrier assault position."));
    ApproachStage.FailureConsequence = FText::FromString(TEXT("The assault cannot proceed until the forward guard force is cleared and the approach route is reached."));
    ApproachStage.ExperienceReward = 450;
    ApproachStage.bCompleteOnTrigger = false;
    Stages.Add(ApproachStage);
    return true;
}

bool AOWChapterOneMissionFlow::ConfigureCarrierBossStage(AOWMissionObjectiveTrigger* InTrigger, AOWInvasionCarrierBoss* InCarrierBoss)
{
    if (!IsValid(InTrigger) || !IsValid(InCarrierBoss) || bFlowStarted || Stages.Num() != 8 ||
        Stages[7].BeatId != FName(TEXT("CarrierApproach"))) return false;
    FOWChapterOneMissionStage BossStage;
    BossStage.BeatId = TEXT("InvasionCarrierBoss");
    BossStage.ObjectiveTrigger = InTrigger;
    BossStage.CarrierBoss = InCarrierBoss;
    BossStage.ObjectiveText = FText::FromString(TEXT("Destroy the invasion carrier's exposed core"));
    BossStage.StoryPurpose = FText::FromString(TEXT("The carrier continues directing the assault on the city. Destroying it will break the local invasion command network."));
    BossStage.SuccessConsequence = FText::FromString(TEXT("The carrier is disabled, the immediate invasion force loses coordination, and LETHAL can regroup."));
    BossStage.FailureConsequence = FText::FromString(TEXT("The carrier remains active and continues striking the battlefield until its core is destroyed."));
    BossStage.ExperienceReward = 600;
    BossStage.bCompleteOnTrigger = false;
    Stages.Add(BossStage);
    return true;
}

bool AOWChapterOneMissionFlow::ConfigureAftermathStage(AOWMissionObjectiveTrigger* InTrigger)
{
    if (!IsValid(InTrigger) || bFlowStarted || Stages.Num() != 9 ||
        Stages[8].BeatId != FName(TEXT("InvasionCarrierBoss"))) return false;
    FOWChapterOneMissionStage AftermathStage;
    AftermathStage.BeatId = TEXT("ChapterAftermath");
    AftermathStage.ObjectiveTrigger = InTrigger;
    AftermathStage.ObjectiveText = FText::FromString(TEXT("Regroup with LETHAL and secure the evacuation perimeter"));
    AftermathStage.StoryPurpose = FText::FromString(TEXT("With the carrier defeated, the team must assess the damage, protect the survivors and prepare for the next threat."));
    AftermathStage.SuccessConsequence = FText::FromString(TEXT("Chapter 1 closes with LETHAL regrouped and the next operation established."));
    AftermathStage.FailureConsequence = FText::FromString(TEXT("The team cannot leave the area until the perimeter is secured and the immediate aftermath is addressed."));
    AftermathStage.ExperienceReward = 300;
    AftermathStage.bCompleteOnTrigger = true;
    AftermathStage.bTriggerChapterAftermath = true;
    Stages.Add(AftermathStage);
    return true;
}

bool AOWChapterOneMissionFlow::StartChapterOne()
{
    if (bFlowStarted || !IsValid(CampaignDirector) || Stages.IsEmpty()) return false;
    for (int32 Index = 0; Index < Stages.Num(); ++Index)
    {
        const FOWChapterOneMissionStage& Stage = Stages[Index];
        if (Stage.BeatId.IsNone() || !IsValid(Stage.ObjectiveTrigger) || Stage.ObjectiveText.IsEmpty() ||
            Stage.StoryPurpose.IsEmpty() || Stage.SuccessConsequence.IsEmpty() || Stage.FailureConsequence.IsEmpty())
        {
            UE_LOG(LogTemp, Error, TEXT("Chapter 1 stage %d is missing BeatId, trigger, objective text, story purpose, success consequence, or failure consequence."), Index);
            return false;
        }
    }
    if (!CampaignDirector->StartCampaign(1)) return false;
    bFlowStarted = true;
    ActivateStage(0);
    return true;
}
void AOWChapterOneMissionFlow::ActivateStage(int32 StageIndex)
{
    if (!Stages.IsValidIndex(StageIndex))
    {
        CurrentStageIndex = INDEX_NONE;
        bWaitingForEncounter = false;
        if (IsValid(CampaignDirector) && CampaignDirector->IsChapterComplete())
        {
            OnChapterOneFlowCompleted();
        }
        else
        {
            UE_LOG(LogTemp, Warning,
                TEXT("Chapter 1 mission-flow stages are exhausted while campaign beats remain. Configure the next stage before continuing."));
        }
        return;
    }
    CurrentStageIndex = StageIndex;
    bWaitingForEncounter = false;
    bStageTriggered = false;
    for (int32 Index = 0; Index < Stages.Num(); ++Index)
        if (IsValid(Stages[Index].ObjectiveTrigger)) Stages[Index].ObjectiveTrigger->SetTriggerEnabled(Index == StageIndex);
    const FOWChapterOneMissionStage& Stage = Stages[StageIndex];
    OnMissionStageStarted(StageIndex, Stage.BeatId, Stage.ObjectiveText);
    OnMissionStageStartedWithContext(StageIndex, Stage.BeatId, Stage.ObjectiveText, Stage.StoryPurpose, Stage.FailureConsequence);
}
void AOWChapterOneMissionFlow::HandleObjectiveTriggered(FName ObjectiveId)
{
    if (!bFlowStarted || !Stages.IsValidIndex(CurrentStageIndex) || bWaitingForEncounter) return;
    const FOWChapterOneMissionStage& Stage = Stages[CurrentStageIndex];
    if (!IsValid(Stage.ObjectiveTrigger) || Stage.ObjectiveTrigger->GetObjectiveId() != ObjectiveId) return;
    bStageTriggered = true;
    OnMissionStageTriggered(CurrentStageIndex, Stage.BeatId);
    if (IsValid(Stage.SquadAssembly))
    {
        bWaitingForEncounter = true;
        if (!Stage.SquadAssembly->BeginAssemblyObjective())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 squad assembly stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.MarshallBriefing))
    {
        bWaitingForEncounter = true;
        if (!Stage.MarshallBriefing->BeginBriefing())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 Marshall briefing stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.HelicopterFireSupport))
    {
        bWaitingForEncounter = true;
        if (!Stage.HelicopterFireSupport->BeginSupportRun())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 helicopter fire-support stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.ArmoredConvoy))
    {
        bWaitingForEncounter = true;
        if (!Stage.ArmoredConvoy->BeginConvoyRoute())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 armored convoy stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.CarrierApproach))
    {
        bWaitingForEncounter = true;
        if (!Stage.CarrierApproach->BeginApproach())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 carrier approach stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.HoldTheLine))
    {
        bWaitingForEncounter = true;
        if (!Stage.HoldTheLine->BeginDefense())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 defense stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.CivilianRescue))
    {
        bWaitingForEncounter = true;
        if (!Stage.CivilianRescue->BeginRescueObjective())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 civilian rescue stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.CarrierBoss))
    {
        bWaitingForEncounter = true;
        if (!Stage.CarrierBoss->StartBossEncounter())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 boss stage '%s' could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (IsValid(Stage.Encounter))
    {
        bWaitingForEncounter = true;
        if (!Stage.Encounter->StartEncounter())
        { bWaitingForEncounter = false; Stage.ObjectiveTrigger->ResetTrigger(); UE_LOG(LogTemp, Warning, TEXT("Chapter 1 stage '%s' encounter could not start."), *Stage.BeatId.ToString()); }
        return;
    }
    if (Stage.bTriggerChapterAftermath) OnChapterOneAftermathTriggered();
    if (Stage.bCompleteOnTrigger) CompleteCurrentStage();
}
void AOWChapterOneMissionFlow::HandleSquadAssemblyCompleted(AOWLethalAssemblyObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) && Stages[CurrentStageIndex].SquadAssembly == CompletedObjective)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}
void AOWChapterOneMissionFlow::HandleCivilianRescueCompleted(AOWCivilianRescueObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) && Stages[CurrentStageIndex].CivilianRescue == CompletedObjective)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}
void AOWChapterOneMissionFlow::HandleCarrierBossDefeated(AOWInvasionCarrierBoss* DefeatedBoss)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) && Stages[CurrentStageIndex].CarrierBoss == DefeatedBoss)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}
void AOWChapterOneMissionFlow::HandleEncounterCompleted()
{
    if (bFlowStarted && bWaitingForEncounter) { bWaitingForEncounter = false; CompleteCurrentStage(); }
}
void AOWChapterOneMissionFlow::HandleHoldTheLineCompleted(AOWHoldTheLineObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].HoldTheLine == CompletedObjective)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}

bool AOWChapterOneMissionFlow::ConfigureHelicopterFireSupportStage(AOWMissionObjectiveTrigger* InTrigger, AOWHelicopterFireSupportObjective* InSupportObjective)
{
    if (!IsValid(InTrigger) || !IsValid(InSupportObjective) || bFlowStarted || Stages.Num() != 5 ||
        Stages[4].BeatId != FName(TEXT("ReachMarshall"))) return false;
    FOWChapterOneMissionStage SupportStage;
    SupportStage.BeatId = TEXT("HelicopterFireSupport");
    SupportStage.ObjectiveTrigger = InTrigger;
    SupportStage.HelicopterFireSupport = InSupportObjective;
    SupportStage.ObjectiveText = FText::FromString(TEXT("From the helicopter, destroy the marked Supreme aircraft threatening the evacuation route"));
    SupportStage.StoryPurpose = FText::FromString(TEXT("Marshall has secured an extraction helicopter. Supreme aircraft are closing on the evacuation corridor; LETHAL must clear the immediate air threat during the flight."));
    SupportStage.SuccessConsequence = FText::FromString(TEXT("The marked hostile aircraft are destroyed and the helicopter can continue toward the armored convoy route."));
    SupportStage.FailureConsequence = FText::FromString(TEXT("The air threat remains active until every assigned hostile aircraft is destroyed; the flight cannot advance."));
    SupportStage.ExperienceReward = 350;
    SupportStage.bCompleteOnTrigger = false;
    Stages.Add(SupportStage);
    return true;
}

void AOWChapterOneMissionFlow::HandleMarshallBriefingCompleted(AOWChapterOneBriefingSequence* CompletedSequence)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].MarshallBriefing == CompletedSequence)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}

void AOWChapterOneMissionFlow::HandleHelicopterSupportCompleted(AOWHelicopterFireSupportObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].HelicopterFireSupport == CompletedObjective)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}

void AOWChapterOneMissionFlow::HandleArmoredConvoyCompleted(AOWArmoredConvoyObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].ArmoredConvoy == CompletedObjective)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}

void AOWChapterOneMissionFlow::HandleCarrierApproachCompleted(AOWCarrierApproachObjective* CompletedObjective)
{
    if (bFlowStarted && bWaitingForEncounter && Stages.IsValidIndex(CurrentStageIndex) &&
        Stages[CurrentStageIndex].CarrierApproach == CompletedObjective)
    { bWaitingForEncounter = false; CompleteCurrentStage(); }
}

bool AOWChapterOneMissionFlow::CompleteCurrentStage()
{
    if (!bFlowStarted || bWaitingForEncounter || !bStageTriggered || !Stages.IsValidIndex(CurrentStageIndex) || !IsValid(CampaignDirector)) return false;
    const int32 CompletedIndex = CurrentStageIndex;
    const FOWChapterOneMissionStage& CompletedStage = Stages[CompletedIndex];
    const FName CompletedBeat = CompletedStage.BeatId;
    if (!CampaignDirector->CompleteCurrentBeat(CompletedBeat)) return false;
    if (CompletedStage.ExperienceReward > 0)
        if (AOWPlayerCharacter* Mike = Cast<AOWPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
            Mike->AwardCampaignXP(CompletedStage.ExperienceReward, CompletedBeat);
    // Blueprint applies the concrete world response after the actual success condition.
    OnMissionStageWorldStateChangeRequested(CompletedIndex, CompletedBeat, CompletedStage.SuccessConsequence);
    OnMissionStageCompleted(CompletedIndex, CompletedBeat);
    ActivateStage(CompletedIndex + 1);
    return true;
}
FName AOWChapterOneMissionFlow::GetCurrentBeatId() const
{
    return Stages.IsValidIndex(CurrentStageIndex) ? Stages[CurrentStageIndex].BeatId : NAME_None;
}
