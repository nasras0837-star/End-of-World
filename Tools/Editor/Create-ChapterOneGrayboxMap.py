import unreal

LEVEL_PATH = "/Game/Maps/ChapterOneGraybox"
CITY_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneCityGraybox"
ARENA_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneCombatArena"
OPENING_ENCOUNTER_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneOpeningEncounter"
CAMPAIGN_DIRECTOR_CLASS_PATH = "/Script/EndOfWorld.OWCampaignDirector"
MISSION_FLOW_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneMissionFlow"
OBJECTIVE_TRIGGER_CLASS_PATH = "/Script/EndOfWorld.OWMissionObjectiveTrigger"
CIVILIAN_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneCivilian"
RESCUE_OBJECTIVE_CLASS_PATH = "/Script/EndOfWorld.OWCivilianRescueObjective"
LETHAL_MEMBER_CLASS_PATH = "/Script/EndOfWorld.OWLethalSquadMember"
LETHAL_ASSEMBLY_CLASS_PATH = "/Script/EndOfWorld.OWLethalAssemblyObjective"
HOLD_THE_LINE_CLASS_PATH = "/Script/EndOfWorld.OWHoldTheLineObjective"
MARSHALL_BRIEFING_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneBriefingSequence"
GAME_MODE_CLASS_PATH = "/Script/EndOfWorld.OWGameMode"

def spawn_required(actor_class, label, location, rotation=unreal.Rotator(0.0, 0.0, 0.0)):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(actor_class, location, rotation)
    if not actor:
        raise RuntimeError("Could not spawn " + label)
    actor.set_actor_label(label)
    return actor

def main():
    unreal.log("END OF WORLD: generating Chapter 1 city graybox map")
    if not unreal.EditorLevelLibrary.new_level(LEVEL_PATH):
        raise RuntimeError("Could not create level: " + LEVEL_PATH)
    unreal.EditorAssetLibrary.make_directory("/Game/Maps")

    city_class = unreal.load_class(None, CITY_CLASS_PATH)
    arena_class = unreal.load_class(None, ARENA_CLASS_PATH)
    opening_encounter_class = unreal.load_class(None, OPENING_ENCOUNTER_CLASS_PATH)
    campaign_director_class = unreal.load_class(None, CAMPAIGN_DIRECTOR_CLASS_PATH)
    mission_flow_class = unreal.load_class(None, MISSION_FLOW_CLASS_PATH)
    objective_trigger_class = unreal.load_class(None, OBJECTIVE_TRIGGER_CLASS_PATH)
    civilian_class = unreal.load_class(None, CIVILIAN_CLASS_PATH)
    rescue_objective_class = unreal.load_class(None, RESCUE_OBJECTIVE_CLASS_PATH)
    lethal_member_class = unreal.load_class(None, LETHAL_MEMBER_CLASS_PATH)
    lethal_assembly_class = unreal.load_class(None, LETHAL_ASSEMBLY_CLASS_PATH)
    hold_the_line_class = unreal.load_class(None, HOLD_THE_LINE_CLASS_PATH)
    marshall_briefing_class = unreal.load_class(None, MARSHALL_BRIEFING_CLASS_PATH)
    game_mode_class = unreal.load_class(None, GAME_MODE_CLASS_PATH)
    if not city_class or not arena_class or not opening_encounter_class or not campaign_director_class or not mission_flow_class or not objective_trigger_class or not civilian_class or not rescue_objective_class or not lethal_member_class or not lethal_assembly_class or not hold_the_line_class or not marshall_briefing_class:
        raise RuntimeError("Could not load Chapter 1 graybox C++ classes. Compile the EndOfWorldEditor target first.")

    city = spawn_required(city_class, "CHAPTER 1 - CITY TO TRANSIT GRAYBOX",
                          unreal.Vector(0.0, 0.0, 0.0))
    arena = spawn_required(arena_class, "CHAPTER 1 - COMBAT ARENA BLOCKOUT",
                           unreal.Vector(17500.0, 0.0, 0.0))
    opening_encounter = spawn_required(opening_encounter_class, "CHAPTER 1 - FIRST SUPREME ENCOUNTER",
                                       unreal.Vector(17500.0, 0.0, 0.0))
    campaign_director = spawn_required(campaign_director_class, "CHAPTER 1 - CAMPAIGN DIRECTOR",
                                       unreal.Vector(0.0, 0.0, 0.0))
    mission_flow = spawn_required(mission_flow_class, "CHAPTER 1 - MISSION FLOW",
                                  unreal.Vector(0.0, 0.0, 0.0))
    city_invasion_trigger = spawn_required(objective_trigger_class, "CHAPTER 1 - CITY INVASION OBJECTIVE",
                                           unreal.Vector(12400.0, 0.0, 110.0))
    city_invasion_trigger.modify()
    city_invasion_trigger.configure_objective("CityInvasion_Start")
    mission_flow.modify()
    if not mission_flow.configure_opening_city_invasion(campaign_director, city_invasion_trigger, opening_encounter):
        raise RuntimeError("Could not configure the Chapter 1 CityInvasion mission stage")
    rescue_objective = spawn_required(rescue_objective_class, "CHAPTER 1 - CIVILIAN RESCUE OBJECTIVE", unreal.Vector(14500.0, 0.0, 0.0))
    rescue_trigger = spawn_required(objective_trigger_class, "CHAPTER 1 - CIVILIAN RESCUE TRIGGER", unreal.Vector(14000.0, 0.0, 110.0))
    rescue_trigger.modify()
    rescue_trigger.configure_objective("CivilianRescue_Start")
    civilians = []
    for index, location in enumerate((unreal.Vector(13700.0, -450.0, 100.0), unreal.Vector(13700.0, 0.0, 100.0), unreal.Vector(13700.0, 450.0, 100.0))):
        civilian = spawn_required(civilian_class, "CHAPTER 1 - RESCUE CIVILIAN " + str(index + 1), location)
        civilian.modify()
        civilian.configure_rescue_objective(rescue_objective)
        civilians.append(civilian)
    rescue_objective.modify()
    if not rescue_objective.configure_civilians_to_rescue(civilians, 3):
        raise RuntimeError("Could not configure the three-civilian rescue objective")
    mission_flow.modify()
    if not mission_flow.configure_civilian_rescue_stage(rescue_trigger, rescue_objective):
        raise RuntimeError("Could not append the CivilianRescue mission stage")

    assembly_objective = spawn_required(lethal_assembly_class, "CHAPTER 1 - LETHAL ASSEMBLY OBJECTIVE", unreal.Vector(16600.0, 0.0, 0.0))
    assembly_trigger = spawn_required(objective_trigger_class, "CHAPTER 1 - LETHAL ASSEMBLY TRIGGER", unreal.Vector(16000.0, 0.0, 110.0))
    assembly_trigger.modify()
    assembly_trigger.configure_objective("LethalAssembles_Start")
    squad_members = []
    squad_positions = (unreal.Vector(14900.0, -650.0, 100.0), unreal.Vector(15100.0, -220.0, 100.0), unreal.Vector(15100.0, 220.0, 100.0), unreal.Vector(14900.0, 650.0, 100.0))
    squad_labels = ("ANDRE - BREACHER", "MARCELLO - HUNTER", "HANK - HEAVY SUPPORT", "SOFIA - PRECISION")
    for label, location in zip(squad_labels, squad_positions):
        member = spawn_required(lethal_member_class, "LETHAL - " + label, location)
        squad_members.append(member)
    assembly_objective.modify()
    if not assembly_objective.configure_required_members(squad_members):
        raise RuntimeError("Could not configure the four LETHAL assembly members")
    mission_flow.modify()
    if not mission_flow.configure_lethal_assembly_stage(assembly_trigger, assembly_objective):
        raise RuntimeError("Could not append the LethalAssembles mission stage")

    defense_objective = spawn_required(hold_the_line_class, "CHAPTER 1 - HOLD THE LINE OBJECTIVE", unreal.Vector(17500.0, 0.0, 0.0))
    defense_trigger = spawn_required(objective_trigger_class, "CHAPTER 1 - HOLD THE LINE TRIGGER", unreal.Vector(17100.0, 0.0, 110.0))
    defense_trigger.modify()
    defense_trigger.configure_objective("HoldTheLine_Start")
    mission_flow.modify()
    if not mission_flow.configure_hold_the_line_stage(defense_trigger, defense_objective):
        raise RuntimeError("Could not append the HoldTheLine mission stage")

    briefing_sequence = spawn_required(marshall_briefing_class, "CHAPTER 1 - MARSHALL BRIEFING SEQUENCE", unreal.Vector(20800.0, 0.0, 0.0))
    briefing_trigger = spawn_required(objective_trigger_class, "CHAPTER 1 - REACH MARSHALL TRIGGER", unreal.Vector(20400.0, 0.0, 110.0))
    briefing_trigger.modify()
    briefing_trigger.configure_objective("ReachMarshall_Start")
    mission_flow.modify()
    if not mission_flow.configure_marshall_briefing_stage(briefing_trigger, briefing_sequence):
        raise RuntimeError("Could not append the ReachMarshall mission stage")

    cube = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube")
    if not cube:
        raise RuntimeError("Could not load the engine cube for the combat arena floor")
    arena_floor = spawn_required(unreal.StaticMeshActor, "CHAPTER 1 - COMBAT ARENA FLOOR",
                                 unreal.Vector(17500.0, 0.0, -50.0))
    arena_floor.static_mesh_component.set_static_mesh(cube)
    arena_floor.set_actor_scale3d(unreal.Vector(90.0, 52.0, 1.0))
    arena_floor.static_mesh_component.set_collision_profile_name("BlockAll")
    # The city actor contains a marker at the opening street entrance.
    # Match the marker's authored world location so Mike begins at the start of the route.
    player_start = spawn_required(unreal.PlayerStart, "MIKE - CHAPTER 1 OPENING",
                                  unreal.Vector(-11600.0, 0.0, 110.0),
                                  unreal.Rotator(0.0, 0.0, 0.0))

    key = spawn_required(unreal.DirectionalLight, "CHAPTER 1 - KEY LIGHT",
                         unreal.Vector(0.0, 0.0, 5000.0),
                         unreal.Rotator(-45.0, -35.0, 0.0))
    sky = spawn_required(unreal.SkyLight, "CHAPTER 1 - SKY LIGHT",
                         unreal.Vector(0.0, 0.0, 3000.0))

    nav = spawn_required(unreal.NavMeshBoundsVolume, "CHAPTER 1 - NAVMESH BOUNDS",
                         unreal.Vector(4500.0, 0.0, 250.0))
    nav.set_actor_scale3d(unreal.Vector(300.0, 100.0, 12.0))

    required = {
        "CHAPTER 1 - CITY TO TRANSIT GRAYBOX",
        "CHAPTER 1 - COMBAT ARENA BLOCKOUT",
        "CHAPTER 1 - FIRST SUPREME ENCOUNTER",
        "CHAPTER 1 - CAMPAIGN DIRECTOR",
        "CHAPTER 1 - MISSION FLOW",
        "CHAPTER 1 - CITY INVASION OBJECTIVE",
        "CHAPTER 1 - CIVILIAN RESCUE OBJECTIVE",
        "CHAPTER 1 - CIVILIAN RESCUE TRIGGER",
        "CHAPTER 1 - RESCUE CIVILIAN 1",
        "CHAPTER 1 - RESCUE CIVILIAN 2",
        "CHAPTER 1 - RESCUE CIVILIAN 3",
        "CHAPTER 1 - LETHAL ASSEMBLY OBJECTIVE",
        "CHAPTER 1 - LETHAL ASSEMBLY TRIGGER",
        "CHAPTER 1 - HOLD THE LINE OBJECTIVE",
        "CHAPTER 1 - HOLD THE LINE TRIGGER",
        "CHAPTER 1 - MARSHALL BRIEFING SEQUENCE",
        "CHAPTER 1 - REACH MARSHALL TRIGGER",
        "LETHAL - ANDRE - BREACHER",
        "LETHAL - MARCELLO - HUNTER",
        "LETHAL - HANK - HEAVY SUPPORT",
        "LETHAL - SOFIA - PRECISION",
        "CHAPTER 1 - COMBAT ARENA FLOOR",
        "MIKE - CHAPTER 1 OPENING",
        "CHAPTER 1 - KEY LIGHT",
        "CHAPTER 1 - SKY LIGHT",
        "CHAPTER 1 - NAVMESH BOUNDS",
    }
    actual = {a.get_actor_label() for a in unreal.EditorLevelLibrary.get_all_level_actors()}
    missing = sorted(required - actual)
    if missing:
        raise RuntimeError("Chapter 1 map missing actors: " + ", ".join(missing))

    if not unreal.EditorLevelLibrary.save_current_level():
        raise RuntimeError("Failed to save Chapter 1 map")
    unreal.log("Saved Chapter 1 graybox map: " + LEVEL_PATH)
    unreal.log("City street, combat arena, campaign director, auto-starting CityInvasion flow, civilian rescue, LETHAL assembly, HoldTheLine defense, and ReachMarshall briefing stages are present.")
    unreal.log_warning("After rescue and LETHAL assembly, the HoldTheLine objective requires 90 seconds of uncontested defense progress. Level Blueprints must register each spawned hostile with RegisterThreat and unregister it on defeat/despawn. Character meshes, animations, Marshall character Blueprint, briefing dialogue, cinematic cameras, vehicles, navigation build and encounter playtesting still require editor authoring and validation.")

if __name__ == "__main__":
    main()
