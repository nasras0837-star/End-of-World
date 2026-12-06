import unreal

LEVEL_PATH = "/Game/Maps/ChapterOneGraybox"
CITY_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneCityGraybox"
ARENA_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneCombatArena"
OPENING_ENCOUNTER_CLASS_PATH = "/Script/EndOfWorld.OWChapterOneOpeningEncounter"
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
    game_mode_class = unreal.load_class(None, GAME_MODE_CLASS_PATH)
    if not city_class or not arena_class or not opening_encounter_class:
        raise RuntimeError("Could not load Chapter 1 graybox C++ classes. Compile the EndOfWorldEditor target first.")

    city = spawn_required(city_class, "CHAPTER 1 - CITY TO TRANSIT GRAYBOX",
                          unreal.Vector(0.0, 0.0, 0.0))
    arena = spawn_required(arena_class, "CHAPTER 1 - COMBAT ARENA BLOCKOUT",
                           unreal.Vector(17500.0, 0.0, 0.0))
    first_contact = spawn_required(opening_encounter_class,
                                   "CHAPTER 1 - FIRST SUPREME CONTACT",
                                   unreal.Vector(12400.0, 0.0, 110.0))
    cube = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube")
    if not cube:
        raise RuntimeError("Could not load the engine cube for the combat arena floor")
    arena_floor = spawn_required(unreal.StaticMeshActor, "CHAPTER 1 - COMBAT ARENA FLOOR",
                                 unreal.Vector(17500.0, 0.0, -50.0))
    arena_floor.static_mesh_component.set_static_mesh(cube)
    arena_floor.set_actor_scale3d(unreal.Vector(80.0, 52.0, 1.0))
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
        "CHAPTER 1 - FIRST SUPREME CONTACT",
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
    unreal.log("City street, impact corridor, transit rescue blockout, combat arena and first-contact encounter actor are present.")
    unreal.log_warning("The first-contact actor is configured to spawn one three-enemy Supreme infantry wave when Mike enters its trigger. Mission-flow stage arrays, civilians, vehicles, navigation build, cinematic assets and encounter playtesting still require editor authoring and validation.")

if __name__ == "__main__":
    main()
