#include "OWChapterOneBriefingSequence.h"

AOWChapterOneBriefingSequence::AOWChapterOneBriefingSequence()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOWChapterOneBriefingSequence::BeginBriefing()
{
    if (bBriefingStarted || bBriefingComplete) return false;
    bBriefingStarted = true;
    OnBriefingPresentationRequested();
    return true;
}

bool AOWChapterOneBriefingSequence::CompleteBriefing()
{
    if (!bBriefingStarted || bBriefingComplete) return false;
    bBriefingComplete = true;
    OnBriefingPresentationCompleted();
    OnBriefingCompleted.Broadcast(this);
    return true;
}
