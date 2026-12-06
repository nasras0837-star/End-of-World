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

def require(condition, message):
    if not condition:
        print(f"FAIL: {message}")
        return False
    print(f"PASS: {message}")
    return True

def main():
    files = [DIRECTOR, OBJECTIVE_H, OBJECTIVE_CPP, SAVE_CPP]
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
    ok &= require("ChapterNumber > 10" in save_cpp,
                  "save validation rejects chapters outside the ten-chapter campaign")
    if ok:
        print(f"\nCampaign backend static validation passed: {len(chapters)} chapters, {len(all_beats)} beats.")
        return 0
    return 1

if __name__ == "__main__":
    sys.exit(main())
