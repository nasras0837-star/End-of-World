import unreal

LEVEL_PATH = "/Game/Maps/ChapterOneGraybox"
CITY_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneCityGraybox"
ARENA_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneCombatArena"
OPENING_ENCOUNTER_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneOpeningEncounter"
CAMPAIGN_DIRECTOR_CLASS_PATH = "/Script/EndOfWorld.OWCampaignDirector"
MISSION_FLOW_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneMissionFlow"
OBJECTIVE_TRIGGER_CLASS_PATH = "/Script/EndOfWorld.OWMissionObjectiveTrigger"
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
    game_mode_class = unreal.load_class(None, GAME_MODE_CLASS_PATH)
    if not city_class or not arena_class or not opening_encounter_class or not campaign_director_class or not mission_flow_class or not objective_trigger_class:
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
    unreal.log("City street, combat arena, campaign director, auto-starting CityInvasion mission flow, objective trigger and first Supreme encounter are present.")
    unreal.log_warning("Mike entering the CityInvasion objective trigger starts the mission-flow-owned three-enemy Supreme encounter. Civilian rescue actors/objective, LETHAL arrival/assembly, vehicles, navigation build, cinematic assets and encounter playtesting still require editor authoring and validation.")

if __name__ == "__main__":
    main()
