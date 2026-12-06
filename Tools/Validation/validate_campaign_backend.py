#!/usr/bin/env python3
"""Static campaign-backend consistency checks; not an Unreal compile or gameplay test."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
DIRECTOR = ROOT / "Source/EndOfWorld/Private/OWCampaignDirector.cpp"
OBJECTIVE_H = ROOT / "Source/EndOfWorld/Public/OWCampaignBeatObjective.h"
OBJECTIVE_CPP = ROOT / "Source/EndOfWorld/Private/OWCampaignBeatObjective.cpp"
SAVE_CPP = ROOT / "Source/EndOfWorld/Private/OWCampaignSaveSubsystem.cpp"
CH1_FLOW_H = ROOT / "Source/EndOfWorld/Public/OWChapterOneMissionFlow.h"
CH1_FLOW_CPP = ROOT / "Source/EndOfWorld/Private/OWChapterOneMissionFlow.cpp"
CH1_MAP_BUILDER = ROOT / "Tools/Editor/Create-ChapterOneGrayboxMap.py"
CHAPTER_BACKENDS = [
    ("Chapter 3 War Machine", "Source/EndOfWorld/Public/OWWarMachineChapterObjective.h", "Source/EndOfWorld/Private/OWWarMachineChapterObjective.cpp"),
    ("Chapter 4 Dreadnought grid", "Source/EndOfWorld/Public/OWDreadnoughtGridObjective.h", "Source/EndOfWorld/Private/OWDreadnoughtGridObjective.cpp"),
    ("Chapter 5 Abomination adaptation", "Source/EndOfWorld/Public/OWAbominationAdaptationDirector.h", "Source/EndOfWorld/Private/OWAbominationAdaptationDirector.cpp"),
    ("Chapter 6 Nora alliance", "Source/EndOfWorld/Public/OWNoraAllianceProgression.h", "Source/EndOfWorld/Private/OWNoraAllianceProgression.cpp"),
    ("Chapter 7 Sofia rescue", "Source/EndOfWorld/Public/OWSofiaRescueProgression.h", "Source/EndOfWorld/Private/OWSofiaRescueProgression.cpp"),
    ("Chapter 8 Artemis relay", "Source/EndOfWorld/Public/OWArtemisRelayObjective.h", "Source/EndOfWorld/Private/OWArtemisRelayObjective.cpp"),
    ("Chapter 9 dual operations", "Source/EndOfWorld/Public/OWChaosDualOperationProgression.h", "Source/EndOfWorld/Private/OWChaosDualOperationProgression.cpp"),
    ("Chapter 10 Oblivion finale", "Source/EndOfWorld/Public/OWOblivionCampaignProgression.h", "Source/EndOfWorld/Private/OWOblivionCampaignProgression.cpp"),
]

def require(condition, message):
    if not condition:
        print(f"FAIL: {message}")
        return False
    print(f"PASS: {message}")
    return True

def main():
    files = [DIRECTOR, OBJECTIVE_H, OBJECTIVE_CPP, SAVE_CPP, CH1_FLOW_H, CH1_FLOW_CPP, CH1_MAP_BUILDER]
    files.extend(ROOT / path for _, header, source in CHAPTER_BACKENDS for path in (header, source))
    missing = [str(p.relative_to(ROOT)) for p in files if not p.is_file()]
    if missing:
        print("Missing required files: " + ", ".join(missing))
        return 2

    director = DIRECTOR.read_text(encoding="utf-8")
    objective_h = OBJECTIVE_H.read_text(encoding="utf-8")
    objective_cpp = OBJECTIVE_CPP.read_text(encoding="utf-8")
    save_cpp = SAVE_CPP.read_text(encoding="utf-8")

    chapters = re.findall(
        r'AddChapter\(\s*(\d+)\s*,\s*TEXT\("([^"]+)"\)\s*,\s*TEXT\("([^"]+)"\)\s*,\s*\{(.*?)\}\s*\);',
        director, re.S
    )
    ok = True
    ok &= require(len(chapters) == 10, "campaign defines exactly ten chapters")
    numbers = [int(c[0]) for c in chapters]
    ok &= require(numbers == list(range(1, 11)), "chapter numbers are contiguous 1–10")
    all_beats = []
    for number, chapter_id, title, body in chapters:
        beats = re.findall(r'TEXT\("([^"]+)"\)', body)
        ok &= require(bool(beats), f"Chapter {number} ({title}) has progression beats")
        all_beats.extend((number, beat) for beat in beats)
    beat_keys = [(number, beat) for number, beat in all_beats]
    ok &= require(len(beat_keys) == len(set(beat_keys)), "no duplicate beat IDs within a chapter")
    ok &= require("RegisterObjectiveAction" in objective_h and "RequiredActionIds" in objective_h,
                  "shared objective exposes authored action requirements")
    ok &= require("RequiredEncounter->StartEncounter()" in objective_cpp and
                  "OnEncounterCompletedNative" in objective_cpp,
                  "shared objective gates completion on encounter events")
    ok &= require("Target->OnDestroyed.AddUniqueDynamic" in objective_cpp and
                  "CompleteCurrentBeat(RequiredBeatId)" in objective_cpp,
                  "shared objective tracks target destruction and exact beat completion")
    ok &= require("RestoreProgress(SaveObject->ChapterIndex" in save_cpp,
                  "checkpoint loading restores the campaign director")
    ok &= require("SaveObject->ChapterIndex > 10" in save_cpp,
                  "save validation rejects chapters outside the ten-chapter campaign")
    director_restore = director[director.find("bool AOWCampaignDirector::RestoreProgress"):director.find("bool AOWCampaignDirector::StartNextChapter")]
    ok &= require("ExpectedCompletedCount" in director_restore and
                  "InCompletedBeatIds.Num() != ExpectedCompletedCount" in director_restore,
                  "checkpoint restore requires the exact completed-beat prefix length")
    ok &= require("SavedCompletedBeat != ExpectedCompletedBeat" in director_restore and
                  "UniqueCompletedBeatIds.Contains" in director_restore,
                  "checkpoint restore rejects out-of-order and duplicate completed beats")

    ok &= require("BroodDefeated" in director,
                  "Chapter 7 separates encounter, squad opening and actual boss defeat")
    chapter_one_flow_h = CH1_FLOW_H.read_text(encoding="utf-8")
    chapter_one_flow_cpp = CH1_FLOW_CPP.read_text(encoding="utf-8")
    map_builder = CH1_MAP_BUILDER.read_text(encoding="utf-8")
    chapter_one_config_order = [
        "configure_opening_city_invasion", "configure_civilian_rescue_stage",
        "configure_lethal_assembly_stage", "configure_hold_the_line_stage",
        "configure_marshall_briefing_stage", "configure_helicopter_fire_support_stage",
        "configure_armored_convoy_stage", "configure_carrier_approach_stage",
        "configure_carrier_boss_stage", "configure_aftermath_stage"
    ]
    positions = [map_builder.find(method) for method in chapter_one_config_order]
    ok &= require(all(position >= 0 for position in positions) and positions == sorted(positions),
                  "Chapter 1 map builder configures all ten mission stages in campaign order")
    helicopter_h = (ROOT / "Source/EndOfWorld/Public/OWHelicopterFireSupportObjective.h").read_text(encoding="utf-8")
    convoy_h = (ROOT / "Source/EndOfWorld/Public/OWArmoredConvoyObjective.h").read_text(encoding="utf-8")
    approach_h = (ROOT / "Source/EndOfWorld/Public/OWCarrierApproachObjective.h").read_text(encoding="utf-8")
    required_setup_methods = ("ConfigureCarrierBossStage", "ConfigureAftermathStage")
    ok &= require(all(method in chapter_one_flow_h for method in required_setup_methods) and
                  "ConfigureRequiredTargets" in helicopter_h and
                  "ConfigureRoute" in convoy_h and "ConfigureApproach" in approach_h,
                  "Chapter 1 exposes boss, aftermath, helicopter, convoy and approach setup APIs")
    ok &= require("OnChapterOneAftermathTriggered" in chapter_one_flow_h and
                  "bTriggerChapterAftermath" in chapter_one_flow_cpp,
                  "Chapter 1 aftermath has an authored cinematic handoff")

    ok &= require("ConfirmFinalOperationStarted" in (ROOT / "Source/EndOfWorld/Public/OWOblivionCampaignProgression.h").read_text(encoding="utf-8") and
                  "RegisterCommandRingNodeDisabled" in (ROOT / "Source/EndOfWorld/Private/OWOblivionCampaignProgression.cpp").read_text(encoding="utf-8") and
                  "ConfirmCitadelReached" in (ROOT / "Source/EndOfWorld/Private/OWOblivionCampaignProgression.cpp").read_text(encoding="utf-8"),
                  "Chapter 10 approach, command-ring and citadel gates are implemented")
    for label, header, source in CHAPTER_BACKENDS:
        header_text = (ROOT / header).read_text(encoding="utf-8")
        source_text = (ROOT / source).read_text(encoding="utf-8")
        ok &= require("UCLASS()" in header_text and "GENERATED_BODY()" in header_text and
                      "CompleteCurrentBeat" in source_text,
                      f"{label} backend is present and owns campaign progression")
        if any(chapter in label for chapter in ("Chapter 6", "Chapter 7", "Chapter 9", "Chapter 10")):
            ok &= require("BeginPlay" in header_text and "GetCompletedBeatIds" in source_text and
                          "OnBeatStarted.AddUniqueDynamic" in source_text,
                          f"{label} restores progression after campaign start and checkpoint loading")
    if ok:
        print(f"\nCampaign backend static validation passed: {len(chapters)} chapters, {len(all_beats)} beats, {len(CHAPTER_BACKENDS)} chapter-specific backends.")
        return 0
    return 1

if __name__ == "__main__":
    sys.exit(main())
