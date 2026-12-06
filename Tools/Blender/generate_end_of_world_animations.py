"""END OF WORLD - original procedural humanoid animation pack generator.

Prerequisite:
  Run generate_end_of_world_characters.py first in Blender 3.6+ / 4.x.
  Then run this script in Blender against the generated FBX roster.

This creates authored, keyframed animation takes on the existing humanoid
skeleton naming convention. These are original procedural/keyframed clips,
NOT motion-capture recordings and NOT final AAA animation. Artist review,
retargeting, IK, polish and Unreal montage/notify setup remain required.
"""
import bpy
import os
import math

ROOT = os.path.abspath(os.getcwd())
CHAR_DIR = os.path.join(ROOT, "END_OF_WORLD_Character_Assets")
OUT = os.path.join(ROOT, "END_OF_WORLD_Animation_Assets")
os.makedirs(OUT, exist_ok=True)

ROSTER = [
    "Mike_Fate", "Captain_Marshall", "Andre_Johnson", "Marcello_Sanchez",
    "Hank_Wilson", "Sofia_Bella", "Nora_The_Queen", "Todd_Lightfield",
    "Brood_The_Brute", "Artemis_The_Warrior", "Hel_The_Torturer",
    "Cruel_The_Executioner", "Oblivion", "First_One", "SHE",
    "Supreme_Infantry", "Civilian_Male", "Civilian_Female", "GENESIS_Avatar"
]

# Each pose maps skeleton bone names to local Euler rotations in degrees.
# Root translation is intentionally restrained; UE character movement remains
# authoritative for locomotion displacement.
def pose(**bones):
    return {name: tuple(math.radians(v) for v in angles)
            for name, angles in bones.items()}

def clip(name, frames, loop=False, tags=None):
    return {"name": name, "frames": frames, "loop": loop, "tags": tags or []}

def core_clips():
    return [
        clip("EOW_Idle_Combat", [
            (1, pose(spine=(1,0,0), chest=(-1,0,0), head=(0,0,0),
                     upperarm_L=(-8,0,-12), upperarm_R=(-8,0,12),
                     forearm_L=(-22,0,-5), forearm_R=(-22,0,5))),
            (12, pose(spine=(1.8,0,0), chest=(-1.5,0,0), head=(0,0,0),
                      upperarm_L=(-8,0,-12), upperarm_R=(-8,0,12),
                      forearm_L=(-22,0,-5), forearm_R=(-22,0,5))),
            (24, pose(spine=(1,0,0), chest=(-1,0,0), head=(0,0,0),
                      upperarm_L=(-8,0,-12), upperarm_R=(-8,0,12),
                      forearm_L=(-22,0,-5), forearm_R=(-22,0,5))),
        ], True, ["idle", "combat"]),
        clip("EOW_Walk_Forward", [
            (1, pose(thigh_L=(25,0,0), thigh_R=(-25,0,0), calf_L=(-8,0,0),
                     calf_R=(18,0,0), upperarm_L=(-18,0,0), upperarm_R=(18,0,0),
                     spine=(2,0,0), chest=(-2,0,0))),
            (5, pose(thigh_L=(0,0,0), thigh_R=(0,0,0), calf_L=(0,0,0),
                     calf_R=(0,0,0), upperarm_L=(0,0,0), upperarm_R=(0,0,0))),
            (9, pose(thigh_L=(-25,0,0), thigh_R=(25,0,0), calf_L=(18,0,0),
                     calf_R=(-8,0,0), upperarm_L=(18,0,0), upperarm_R=(-18,0,0),
                     spine=(-2,0,0), chest=(2,0,0))),
            (13, pose(thigh_L=(0,0,0), thigh_R=(0,0,0), calf_L=(0,0,0),
                      calf_R=(0,0,0), upperarm_L=(0,0,0), upperarm_R=(0,0,0))),
            (17, pose(thigh_L=(25,0,0), thigh_R=(-25,0,0), calf_L=(-8,0,0),
                      calf_R=(18,0,0), upperarm_L=(-18,0,0), upperarm_R=(18,0,0),
                      spine=(2,0,0), chest=(-2,0,0))),
        ], True, ["locomotion", "walk"]),
        clip("EOW_Run_Forward", [
            (1, pose(thigh_L=(42,0,0), thigh_R=(-42,0,0), calf_L=(-18,0,0),
                     calf_R=(35,0,0), upperarm_L=(-35,0,0), upperarm_R=(35,0,0),
                     forearm_L=(-45,0,0), forearm_R=(-45,0,0), spine=(8,0,0))),
            (5, pose(thigh_L=(-38,0,0), thigh_R=(38,0,0), calf_L=(38,0,0),
                     calf_R=(-18,0,0), upperarm_L=(32,0,0), upperarm_R=(-32,0,0),
                     forearm_L=(-45,0,0), forearm_R=(-45,0,0), spine=(8,0,0))),
            (9, pose(thigh_L=(42,0,0), thigh_R=(-42,0,0), calf_L=(-18,0,0),
                     calf_R=(35,0,0), upperarm_L=(-35,0,0), upperarm_R=(35,0,0),
                     forearm_L=(-45,0,0), forearm_R=(-45,0,0), spine=(8,0,0))),
        ], True, ["locomotion", "run"]),
        clip("EOW_Sprint_Forward", [
            (1, pose(thigh_L=(55,0,0), thigh_R=(-55,0,0), calf_L=(-25,0,0),
                     calf_R=(48,0,0), upperarm_L=(-48,0,0), upperarm_R=(48,0,0),
                     forearm_L=(-65,0,0), forearm_R=(-65,0,0), spine=(14,0,0),
                     head=(-4,0,0))),
            (5, pose(thigh_L=(-50,0,0), thigh_R=(50,0,0), calf_L=(48,0,0),
                     calf_R=(-25,0,0), upperarm_L=(45,0,0), upperarm_R=(-45,0,0),
                     forearm_L=(-65,0,0), forearm_R=(-65,0,0), spine=(14,0,0),
                     head=(-4,0,0))),
            (9, pose(thigh_L=(55,0,0), thigh_R=(-55,0,0), calf_L=(-25,0,0),
                     calf_R=(48,0,0), upperarm_L=(-48,0,0), upperarm_R=(48,0,0),
                     forearm_L=(-65,0,0), forearm_R=(-65,0,0), spine=(14,0,0),
                     head=(-4,0,0))),
        ], True, ["locomotion", "sprint"]),
        clip("EOW_Cover_Enter", [
            (1, pose(spine=(4,0,0), thigh_L=(-12,0,0), thigh_R=(-12,0,0),
                     upperarm_L=(12,0,-18), upperarm_R=(12,0,18))),
            (6, pose(spine=(18,0,0), thigh_L=(28,0,0), thigh_R=(28,0,0),
                     calf_L=(-35,0,0), calf_R=(-35,0,0),
                     upperarm_L=(25,0,-20), upperarm_R=(25,0,20))),
            (12, pose(spine=(8,0,0), thigh_L=(12,0,0), thigh_R=(12,0,0),
                      calf_L=(-15,0,0), calf_R=(-15,0,0))),
            (16, pose()),
        ], False, ["cover", "transition"]),
        clip("EOW_Cover_Idle", [
            (1, pose(spine=(8,0,0), thigh_L=(12,0,0), thigh_R=(12,0,0),
                     upperarm_L=(18,0,-20), upperarm_R=(18,0,20))),
            (12, pose(spine=(8,0,0), thigh_L=(12,0,0), thigh_R=(12,0,0),
                      upperarm_L=(18,0,-20), upperarm_R=(18,0,20))),
        ], True, ["cover", "idle"]),
        clip("EOW_Cover_Peek_Left", [
            (1, pose(spine=(5,0,-5), chest=(0,0,-5), head=(0,0,-8))),
            (5, pose(spine=(0,0,-24), chest=(0,0,-18), head=(0,0,-12),
                     upperarm_L=(-32,0,-18), upperarm_R=(-40,0,12))),
            (10, pose(spine=(0,0,-18), chest=(0,0,-14), head=(0,0,-10))),
            (14, pose(spine=(8,0,0), chest=(0,0,0), head=(0,0,0))),
        ], False, ["cover", "peek"]),
        clip("EOW_Cover_Peek_Right", [
            (1, pose(spine=(5,0,5), chest=(0,0,5), head=(0,0,8))),
            (5, pose(spine=(0,0,24), chest=(0,0,18), head=(0,0,12),
                     upperarm_L=(-40,0,-12), upperarm_R=(-32,0,18))),
            (10, pose(spine=(0,0,18), chest=(0,0,14), head=(0,0,10))),
            (14, pose(spine=(8,0,0), chest=(0,0,0), head=(0,0,0))),
        ], False, ["cover", "peek"]),
        clip("EOW_Weapon_Switch", [
            (1, pose(upperarm_L=(-28,0,-18), upperarm_R=(-28,0,18),
                     forearm_L=(-42,0,0), forearm_R=(-42,0,0))),
            (7, pose(upperarm_L=(8,0,-30), upperarm_R=(8,0,30),
                     forearm_L=(-75,0,0), forearm_R=(-75,0,0))),
            (13, pose(upperarm_L=(-42,0,-18), upperarm_R=(-45,0,18),
                      forearm_L=(-35,0,0), forearm_R=(-32,0,0))),
            (18, pose(upperarm_L=(-42,0,-18), upperarm_R=(-45,0,18),
                      forearm_L=(-35,0,0), forearm_R=(-32,0,0))),
        ], False, ["weapon", "switch"]),
        clip("EOW_Grenade_Throw", [
            (1, pose(spine=(-8,0,-8), upperarm_R=(-55,0,20), forearm_R=(-85,0,0),
                     upperarm_L=(-28,0,-15))),
            (6, pose(spine=(-15,0,-12), upperarm_R=(25,0,35), forearm_R=(-110,0,0),
                     upperarm_L=(-25,0,-15))),
            (9, pose(spine=(18,0,18), chest=(12,0,12), upperarm_R=(-95,0,-20),
                     forearm_R=(-18,0,0), thigh_L=(-12,0,0))),
            (16, pose(spine=(4,0,0), upperarm_R=(-18,0,8), forearm_R=(-22,0,0))),
            (20, pose()),
        ], False, ["weapon", "throw"]),
        clip("EOW_Blade_Parry_Counter", [
            (1, pose(spine=(-5,0,0), upperarm_L=(-48,0,-28),
                     upperarm_R=(-48,0,28), forearm_L=(-55,0,0), forearm_R=(-55,0,0))),
            (4, pose(spine=(-12,0,0), upperarm_L=(-65,0,-30),
                     upperarm_R=(-65,0,30), forearm_L=(-75,0,0), forearm_R=(-75,0,0))),
            (8, pose(spine=(15,0,0), chest=(12,0,0), upperarm_R=(-100,0,-25),
                     forearm_R=(-18,0,0), thigh_L=(-15,0,0))),
            (14, pose(spine=(3,0,0), upperarm_R=(-22,0,8), forearm_R=(-25,0,0))),
            (18, pose()),
        ], False, ["melee", "parry"]),
        clip("EOW_Rifle_Aim_Idle", [
            (1, pose(upperarm_L=(-42,0,-18), upperarm_R=(-48,0,12),
                     forearm_L=(-35,0,-4), forearm_R=(-28,0,4),
                     hand_L=(0,0,0), hand_R=(0,0,0), spine=(0,0,0))),
            (12, pose(upperarm_L=(-43,0,-18), upperarm_R=(-49,0,12),
                      forearm_L=(-36,0,-4), forearm_R=(-29,0,4),
                      hand_L=(0,0,0), hand_R=(0,0,0), spine=(0,0,0))),
        ], True, ["weapon", "aim"]),
        clip("EOW_Rifle_Fire", [
            (1, pose(upperarm_L=(-43,0,-18), upperarm_R=(-49,0,12),
                     forearm_L=(-36,0,-4), forearm_R=(-29,0,4))),
            (2, pose(upperarm_L=(-48,0,-18), upperarm_R=(-59,0,12),
                     forearm_L=(-42,0,-4), forearm_R=(-34,0,4),
                     spine=(-3,0,0), head=(2,0,0))),
            (4, pose(upperarm_L=(-43,0,-18), upperarm_R=(-49,0,12),
                     forearm_L=(-36,0,-4), forearm_R=(-29,0,4))),
            (7, pose(upperarm_L=(-43,0,-18), upperarm_R=(-49,0,12),
                     forearm_L=(-36,0,-4), forearm_R=(-29,0,4))),
        ], False, ["weapon", "fire"]),
        clip("EOW_Melee_Light_Right", [
            (1, pose(spine=(0,-8,0), chest=(0,-8,0), upperarm_R=(-20,0,30),
                     forearm_R=(-35,0,0))),
            (5, pose(spine=(0,18,0), chest=(0,28,0), upperarm_R=(-65,0,-35),
                     forearm_R=(-20,0,0), thigh_L=(-12,0,0))),
            (9, pose(spine=(0,4,0), chest=(0,4,0), upperarm_R=(-25,0,0),
                     forearm_R=(-30,0,0))),
            (13, pose(spine=(0,0,0), chest=(0,0,0), upperarm_R=(-8,0,12),
                      forearm_R=(-20,0,0))),
        ], False, ["melee", "light"]),
        clip("EOW_Melee_Heavy_Overhead", [
            (1, pose(spine=(-4,0,0), upperarm_R=(-35,0,18),
                     forearm_R=(-70,0,0), upperarm_L=(-25,0,-15))),
            (6, pose(spine=(-12,0,0), chest=(-8,0,0), upperarm_R=(35,0,10),
                     forearm_R=(-105,0,0), upperarm_L=(-35,0,-15))),
            (10, pose(spine=(22,0,0), chest=(18,0,0), upperarm_R=(-85,0,-8),
                      forearm_R=(-12,0,0), upperarm_L=(-18,0,-12),
                      thigh_L=(-15,0,0))),
            (16, pose(spine=(4,0,0), chest=(2,0,0), upperarm_R=(-12,0,8),
                      forearm_R=(-22,0,0))),
            (22, pose()),
        ], False, ["melee", "heavy"]),
        clip("EOW_Dodge_Left", [
            (1, pose(spine=(0,0,-8), chest=(0,0,-5), thigh_L=(-12,0,0),
                     thigh_R=(12,0,0), upperarm_L=(-18,0,-20), upperarm_R=(-18,0,20))),
            (4, pose(spine=(0,0,-24), chest=(0,0,-12), thigh_L=(-35,0,0),
                     thigh_R=(30,0,0), calf_L=(30,0,0), calf_R=(-20,0,0))),
            (8, pose(spine=(0,0,-12), chest=(0,0,-8), thigh_L=(15,0,0),
                     thigh_R=(-15,0,0), calf_L=(-12,0,0), calf_R=(15,0,0))),
            (13, pose(spine=(0,0,0), chest=(0,0,0), thigh_L=(0,0,0), thigh_R=(0,0,0))),
        ], False, ["defense", "dodge"]),
        clip("EOW_Dodge_Right", [
            (1, pose(spine=(0,0,8), chest=(0,0,5), thigh_L=(12,0,0),
                     thigh_R=(-12,0,0), upperarm_L=(-18,0,-20), upperarm_R=(-18,0,20))),
            (4, pose(spine=(0,0,24), chest=(0,0,12), thigh_L=(30,0,0),
                     thigh_R=(-35,0,0), calf_L=(-20,0,0), calf_R=(30,0,0))),
            (8, pose(spine=(0,0,12), chest=(0,0,8), thigh_L=(-15,0,0),
                     thigh_R=(15,0,0), calf_L=(15,0,0), calf_R=(-12,0,0))),
            (13, pose(spine=(0,0,0), chest=(0,0,0), thigh_L=(0,0,0), thigh_R=(0,0,0))),
        ], False, ["defense", "dodge"]),
        clip("EOW_HitReact_Front", [
            (1, pose(spine=(-4,0,0), chest=(-5,0,0), head=(-4,0,0),
                     upperarm_L=(12,0,-18), upperarm_R=(12,0,18))),
            (4, pose(spine=(-18,0,0), chest=(-12,0,0), head=(-8,0,0),
                     upperarm_L=(35,0,-35), upperarm_R=(35,0,35),
                     thigh_L=(-8,0,0), thigh_R=(-8,0,0))),
            (9, pose(spine=(-5,0,0), chest=(-3,0,0), head=(-2,0,0),
                     upperarm_L=(10,0,-12), upperarm_R=(10,0,12))),
            (15, pose()),
        ], False, ["reaction", "hit"]),
        clip("EOW_HitReact_Back", [
            (1, pose(spine=(4,0,0), chest=(4,0,0), head=(3,0,0))),
            (4, pose(spine=(20,0,0), chest=(15,0,0), head=(8,0,0),
                     upperarm_L=(25,0,-25), upperarm_R=(25,0,25),
                     thigh_L=(8,0,0), thigh_R=(8,0,0))),
            (9, pose(spine=(6,0,0), chest=(5,0,0), head=(3,0,0))),
            (15, pose()),
        ], False, ["reaction", "hit"]),
        clip("EOW_Block_Hold", [
            (1, pose(spine=(-3,0,0), upperarm_L=(-48,0,-30),
                     upperarm_R=(-48,0,30), forearm_L=(-55,0,0), forearm_R=(-55,0,0))),
            (12, pose(spine=(-3,0,0), upperarm_L=(-48,0,-30),
                      upperarm_R=(-48,0,30), forearm_L=(-55,0,0), forearm_R=(-55,0,0))),
        ], True, ["defense", "block"]),
        clip("EOW_Downed", [
            (1, pose(spine=(35,0,0), chest=(18,0,0), head=(18,0,0),
                     thigh_L=(65,0,0), thigh_R=(35,0,0), calf_L=(-65,0,0),
                     calf_R=(-25,0,0), upperarm_L=(35,0,-25), upperarm_R=(35,0,25))),
            (12, pose(spine=(38,0,0), chest=(20,0,0), head=(18,0,0),
                      thigh_L=(65,0,0), thigh_R=(35,0,0), calf_L=(-65,0,0),
                      calf_R=(-25,0,0), upperarm_L=(35,0,-25), upperarm_R=(35,0,25))),
        ], True, ["recovery", "downed"]),
        clip("EOW_Death_Fall", [
            (1, pose(spine=(-5,0,0), upperarm_L=(18,0,-18), upperarm_R=(18,0,18))),
            (5, pose(spine=(25,0,0), chest=(18,0,0), head=(10,0,0),
                     thigh_L=(25,0,0), thigh_R=(-10,0,0),
                     upperarm_L=(50,0,-35), upperarm_R=(45,0,35))),
            (12, pose(spine=(55,0,0), chest=(25,0,0), head=(18,0,0),
                      thigh_L=(75,0,0), thigh_R=(45,0,0),
                      calf_L=(-55,0,0), calf_R=(-25,0,0),
                      upperarm_L=(65,0,-40), upperarm_R=(60,0,40))),
            (20, pose(spine=(55,0,0), chest=(25,0,0), head=(18,0,0),
                      thigh_L=(75,0,0), thigh_R=(45,0,0),
                      calf_L=(-55,0,0), calf_R=(-25,0,0),
                      upperarm_L=(65,0,-40), upperarm_R=(60,0,40))),
        ], False, ["death"])
    ]

def squad_clips(character):
    if character == "Andre_Johnson":
        return [clip("EOW_Andre_Heavy_Breacher_Strike", [
            (1, pose(spine=(-18,0,0), upperarm_R=(-65,0,24), forearm_R=(-70,0,0),
                     upperarm_L=(-30,0,-18))),
            (8, pose(spine=(26,0,0), chest=(18,0,0), upperarm_R=(-105,0,-25),
                     forearm_R=(-12,0,0), thigh_L=(-22,0,0), thigh_R=(-10,0,0))),
            (16, pose(spine=(4,0,0), upperarm_R=(-20,0,8), forearm_R=(-24,0,0))),
            (22, pose()),
        ], False, ["squad", "andre", "heavy"])]
    if character == "Marcello_Sanchez":
        return [clip("EOW_Marcello_Precision_Rifle_Aim", [
            (1, pose(spine=(0,0,0), head=(0,0,0), upperarm_L=(-44,0,-16),
                     upperarm_R=(-48,0,10), forearm_L=(-38,0,0), forearm_R=(-30,0,0))),
            (12, pose(spine=(-2,0,0), head=(-1,0,0), upperarm_L=(-44,0,-16),
                      upperarm_R=(-48,0,10), forearm_L=(-38,0,0), forearm_R=(-30,0,0))),
        ], True, ["squad", "marcello", "precision"])]
    if character == "Hank_Wilson":
        return [clip("EOW_Hank_Heavy_Weapon_Brace", [
            (1, pose(spine=(10,0,0), upperarm_L=(-52,0,-24), upperarm_R=(-55,0,20),
                     forearm_L=(-48,0,0), forearm_R=(-50,0,0), thigh_L=(-8,0,0),
                     thigh_R=(-8,0,0))),
            (8, pose(spine=(8,0,0), chest=(-3,0,0), upperarm_L=(-55,0,-24),
                     upperarm_R=(-58,0,20), forearm_L=(-52,0,0), forearm_R=(-54,0,0))),
            (16, pose(spine=(10,0,0), upperarm_L=(-52,0,-24), upperarm_R=(-55,0,20),
                      forearm_L=(-48,0,0), forearm_R=(-50,0,0))),
        ], True, ["squad", "hank", "heavy"])]
    if character == "Sofia_Bella":
        return [clip("EOW_Sofia_Agile_Evasive_Dodge", [
            (1, pose(spine=(0,0,-8), upperarm_L=(-15,0,-18), upperarm_R=(-15,0,18),
                     thigh_L=(-10,0,0), thigh_R=(10,0,0))),
            (4, pose(spine=(0,0,-28), chest=(0,0,-14), thigh_L=(-42,0,0),
                     thigh_R=(32,0,0), calf_L=(28,0,0), calf_R=(-18,0,0))),
            (8, pose(spine=(0,0,-12), thigh_L=(12,0,0), thigh_R=(-12,0,0))),
            (13, pose()),
        ], False, ["squad", "sofia", "agile"])]
    if character == "Captain_Marshall":
        return [clip("EOW_Marshall_Command_Gesture", [
            (1, pose(spine=(0,0,0), upperarm_R=(-25,0,15), forearm_R=(-45,0,0))),
            (6, pose(spine=(0,0,4), upperarm_R=(-55,0,22), forearm_R=(-20,0,0),
                     head=(0,0,5))),
            (12, pose(spine=(0,0,0), upperarm_R=(-25,0,15), forearm_R=(-45,0,0))),
            (18, pose()),
        ], False, ["squad", "marshall", "command"])]
    if character == "Mike_Fate":
        return [clip("EOW_Mike_Nuke_Thermal_Blade_Execution", [
            (1, pose(spine=(-8,0,0), upperarm_R=(-55,0,24), forearm_R=(-70,0,0),
                     upperarm_L=(-28,0,-18))),
            (7, pose(spine=(-16,0,0), chest=(-8,0,0), upperarm_R=(22,0,30),
                     forearm_R=(-95,0,0), thigh_L=(-12,0,0))),
            (12, pose(spine=(24,0,0), chest=(16,0,0), upperarm_R=(-115,0,-24),
                      forearm_R=(-8,0,0), thigh_L=(-20,0,0))),
            (18, pose(spine=(4,0,0), upperarm_R=(-24,0,8), forearm_R=(-25,0,0))),
            (24, pose()),
        ], False, ["player", "mike", "execution"])]
    return []

def supreme_clips():
    return [
        clip("EOW_Supreme_Attack_Telegraph", [
            (1, pose(spine=(-4,0,0), upperarm_R=(-20,0,20), forearm_R=(-35,0,0))),
            (8, pose(spine=(-12,0,0), chest=(-8,0,0), upperarm_R=(-55,0,30),
                     forearm_R=(-75,0,0), thigh_L=(-12,0,0))),
            (14, pose(spine=(-8,0,0), chest=(-4,0,0), upperarm_R=(-60,0,25),
                      forearm_R=(-65,0,0), head=(-3,0,0))),
        ], False, ["enemy", "telegraph"]),
        clip("EOW_Supreme_Melee_Strike", [
            (1, pose(spine=(-8,0,0), upperarm_R=(-60,0,25), forearm_R=(-65,0,0))),
            (5, pose(spine=(22,0,0), chest=(15,0,0), upperarm_R=(-95,0,-25),
                     forearm_R=(-15,0,0), thigh_L=(-18,0,0))),
            (10, pose(spine=(5,0,0), chest=(4,0,0), upperarm_R=(-30,0,5),
                      forearm_R=(-25,0,0))),
            (16, pose()),
        ], False, ["enemy", "attack"]),
        clip("EOW_Supreme_HitReact", [
            (1, pose(spine=(-5,0,0), upperarm_L=(12,0,-15), upperarm_R=(12,0,15))),
            (4, pose(spine=(-22,0,0), chest=(-15,0,0), head=(-8,0,0),
                     upperarm_L=(38,0,-32), upperarm_R=(38,0,32))),
            (11, pose(spine=(-4,0,0), chest=(-2,0,0))),
            (16, pose()),
        ], False, ["enemy", "reaction"]),
    ]

def boss_clips(character):
    if character == "Brood_The_Brute":
        return [
            clip("EOW_Brood_Charge", [
                (1, pose(spine=(18,0,0), head=(-8,0,0), upperarm_L=(-25,0,-25),
                         upperarm_R=(-25,0,25), thigh_L=(35,0,0), thigh_R=(-35,0,0))),
                (5, pose(spine=(20,0,0), head=(-8,0,0), upperarm_L=(-35,0,-25),
                         upperarm_R=(-35,0,25), thigh_L=(-45,0,0), thigh_R=(45,0,0))),
                (9, pose(spine=(18,0,0), head=(-8,0,0), upperarm_L=(-25,0,-25),
                         upperarm_R=(-25,0,25), thigh_L=(35,0,0), thigh_R=(-35,0,0))),
            ], True, ["boss", "charge"]),
            clip("EOW_Brood_Ground_Smash", [
                (1, pose(spine=(-18,0,0), upperarm_L=(-90,0,-20), upperarm_R=(-90,0,20))),
                (7, pose(spine=(-25,0,0), upperarm_L=(-120,0,-25), upperarm_R=(-120,0,25))),
                (11, pose(spine=(28,0,0), chest=(18,0,0), upperarm_L=(35,0,-20),
                          upperarm_R=(35,0,20), thigh_L=(-25,0,0), thigh_R=(-25,0,0))),
                (20, pose()),
            ], False, ["boss", "slam"])
        ]
    if character == "Nora_The_Queen":
        return [clip("EOW_Nora_Precision_Strike", [
            (1, pose(spine=(-5,0,-8), upperarm_R=(-35,0,18), forearm_R=(-45,0,0))),
            (5, pose(spine=(8,0,12), chest=(8,0,8), upperarm_R=(-85,0,-25),
                     forearm_R=(-20,0,0), thigh_L=(-15,0,0))),
            (11, pose(spine=(2,0,0), upperarm_R=(-25,0,8), forearm_R=(-25,0,0))),
            (16, pose()),
        ], False, ["boss", "nora"])]
    if character == "Artemis_The_Warrior":
        return [clip("EOW_Artemis_Weapon_Lunge", [
            (1, pose(spine=(-12,0,0), upperarm_R=(-60,0,25), forearm_R=(-70,0,0))),
            (6, pose(spine=(18,0,0), chest=(12,0,0), upperarm_R=(-95,0,-15),
                     forearm_R=(-15,0,0), thigh_L=(-25,0,0))),
            (12, pose(spine=(4,0,0), upperarm_R=(-25,0,0), forearm_R=(-25,0,0))),
            (18, pose()),
        ], False, ["boss", "artemis"])]
    if character == "Hel_The_Torturer":
        return [clip("EOW_Hel_Heavy_Thrust", [
            (1, pose(spine=(-15,0,0), upperarm_R=(-75,0,10), forearm_R=(-55,0,0))),
            (8, pose(spine=(18,0,0), chest=(12,0,0), upperarm_R=(-105,0,-8),
                     forearm_R=(-10,0,0), thigh_R=(-15,0,0))),
            (14, pose(spine=(3,0,0), upperarm_R=(-30,0,0), forearm_R=(-25,0,0))),
            (20, pose()),
        ], False, ["boss", "hel"])]
    if character == "Cruel_The_Executioner":
        return [clip("EOW_Cruel_Execution_Strike", [
            (1, pose(spine=(-20,0,0), upperarm_R=(-65,0,25), forearm_R=(-80,0,0))),
            (9, pose(spine=(25,0,0), chest=(16,0,0), upperarm_R=(-110,0,-25),
                     forearm_R=(-10,0,0), thigh_L=(-20,0,0))),
            (15, pose(spine=(4,0,0), upperarm_R=(-30,0,5), forearm_R=(-25,0,0))),
            (22, pose()),
        ], False, ["boss", "cruel"])]
    if character == "Oblivion":
        return [clip("EOW_Oblivion_Overwhelming_Strike", [
            (1, pose(spine=(-20,0,0), upperarm_R=(-65,0,18), forearm_R=(-75,0,0))),
            (10, pose(spine=(-28,0,0), chest=(-18,0,0), upperarm_R=(10,0,15),
                      forearm_R=(-95,0,0))),
            (16, pose(spine=(30,0,0), chest=(22,0,0), upperarm_R=(-120,0,-18),
                      forearm_R=(-5,0,0), thigh_L=(-25,0,0), thigh_R=(-25,0,0))),
            (26, pose()),
        ], False, ["boss", "oblivion"])]
    return []

def set_pose(rig, values, frame):
    for bone in rig.pose.bones:
        bone.rotation_mode = "XYZ"
        bone.rotation_euler = (0.0, 0.0, 0.0)
        bone.location = (0.0, 0.0, 0.0)
    for bone_name, angles in values.items():
        pb = rig.pose.bones.get(bone_name)
        if pb:
            pb.rotation_mode = "XYZ"
            pb.rotation_euler = angles
    for bone in rig.pose.bones:
        bone.keyframe_insert(data_path="rotation_euler", frame=frame, group=bone.name)

def make_actions(rig, character):
    all_clips = core_clips()
    if character == "Supreme_Infantry" or character in (
        "Brood_The_Brute", "Artemis_The_Warrior", "Hel_The_Torturer",
        "Cruel_The_Executioner", "Nora_The_Queen", "Oblivion"
    ):
        all_clips += supreme_clips()
    all_clips += boss_clips(character)
    all_clips += squad_clips(character)
    non_combat = {
        "Todd_Lightfield", "Civilian_Male", "Civilian_Female",
        "First_One", "SHE", "GENESIS_Avatar"
    }
    if character in non_combat:
        blocked_tags = {"combat", "weapon", "melee", "defense", "enemy", "boss"}
        all_clips = [entry for entry in all_clips
                     if not blocked_tags.intersection(entry["tags"])]
    ad = rig.animation_data_create()
    ad.action = None
    for track in list(ad.nla_tracks):
        ad.nla_tracks.remove(track)
    for definition in all_clips:
        action = bpy.data.actions.new(name=character + "__" + definition["name"])
        ad.action = action
        for frame, values in definition["frames"]:
            set_pose(rig, values, frame)
        action["character"] = character
        action["clip_name"] = definition["name"]
        action["looping"] = definition["loop"]
        action["tags"] = ",".join(definition["tags"])
        # Add a named NLA strip so the FBX export contains a distinct take.
        track = ad.nla_tracks.new()
        track.name = definition["name"]
        strip = track.strips.new(definition["name"], int(action.frame_range[0]), action)
        strip.blend_type = "REPLACE"
        strip.extrapolation = "NOTHING"
    ad.action = None
    return len(all_clips)

def clean_scene():
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete(use_global=False)
    for datablocks in (bpy.data.actions, bpy.data.armatures, bpy.data.meshes):
        # Do not purge materials: imported FBX materials may be referenced by meshes.
        pass

def process_character(character):
    source = os.path.join(CHAR_DIR, character + ".fbx")
    if not os.path.isfile(source):
        print("SKIP missing character FBX:", source)
        return False
    clean_scene()
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=source)
    imported = [obj for obj in bpy.data.objects if obj not in before]
    rigs = [obj for obj in imported if obj.type == "ARMATURE"]
    if not rigs:
        print("ERROR no armature found in", source)
        return False
    rig = rigs[0]
    mesh_objects = [obj for obj in imported if obj.type == "MESH"]
    rig.animation_data_create()
    count = make_actions(rig, character)
    bpy.ops.object.select_all(action="DESELECT")
    for obj in [rig] + mesh_objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = rig
    folder = os.path.join(OUT, character)
    os.makedirs(folder, exist_ok=True)
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(folder, character + "_AnimationSource.blend"))
    bpy.context.scene.frame_start = 1
    bpy.context.scene.frame_end = 30
    bpy.ops.export_scene.fbx(
        filepath=os.path.join(folder, character + "_AnimationPack.fbx"),
        use_selection=True, object_types={"ARMATURE", "MESH"},
        apply_unit_scale=True, add_leaf_bones=False, bake_anim=True,
        bake_anim_use_nla_strips=True, bake_anim_use_all_actions=False,
        bake_anim_force_startend_keying=True, bake_anim_step=1,
        bake_anim_simplify_factor=0.0
    )
    print("Generated", character, "with", count, "authored animation takes")
    return True

if __name__ == "__main__":
    completed = 0
    for character in ROSTER:
        if process_character(character):
            completed += 1
    print("Animation packs generated:", completed, "of", len(ROSTER))
    print("Output:", OUT)
