import unreal

LEVEL_PATH = "/Game/Maps/UpgradeMenuTest"
ARENA_CENTER = unreal.Vector(0.0, 0.0, 0.0)
CUBE_PATH = "/Engine/BasicShapes/Cube"
SPHERE_PATH = "/Engine/BasicShapes/Sphere"

def spawn_mesh(mesh_asset, name, location, scale, material=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, location, unreal.Rotator(0.0, 0.0, 0.0))
    actor.set_actor_label(name)
    component = actor.static_mesh_component
    component.set_static_mesh(mesh_asset)
    actor.set_actor_scale3d(scale)
    if material:
        component.set_material(0, material)
    component.set_collision_profile_name("BlockAll")
    return actor

def main():
    unreal.log("END OF WORLD: generating upgrade menu validation map")
    if not unreal.EditorLevelLibrary.new_level(LEVEL_PATH):
        raise RuntimeError("Could not create level at " + LEVEL_PATH)

    cube = unreal.EditorAssetLibrary.load_asset(CUBE_PATH)
    sphere = unreal.EditorAssetLibrary.load_asset(SPHERE_PATH)
    if not cube or not sphere:
        raise RuntimeError("UE basic shape assets could not be loaded")

    # A wide, collision-enabled platform with visible perimeter walls.
    spawn_mesh(cube, "TEST ARENA - FLOOR", unreal.Vector(0, 0, -60), unreal.Vector(60, 60, 1))
    wall_specs = [
        ("NORTH WALL", unreal.Vector(0, 3000, 300), unreal.Vector(60, 1, 6)),
        ("SOUTH WALL", unreal.Vector(0, -3000, 300), unreal.Vector(60, 1, 6)),
        ("EAST WALL", unreal.Vector(3000, 0, 300), unreal.Vector(1, 60, 6)),
        ("WEST WALL", unreal.Vector(-3000, 0, 300), unreal.Vector(1, 60, 6)),
    ]
    for name, loc, scale in wall_specs:
        spawn_mesh(cube, name, loc, scale)

    # Three low cover blocks provide a simple movement/cover test lane.
    for index, x in enumerate([-1200.0, 0.0, 1200.0]):
        spawn_mesh(cube, "COVER BLOCK %02d" % (index + 1),
                   unreal.Vector(x, 700, 55), unreal.Vector(3.0, 1.2, 1.1))

    # Lighting and a player start. The project's AOWGameMode selects AOWPlayerCharacter.
    light = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.DirectionalLight, unreal.Vector(0, 0, 1800), unreal.Rotator(-45, 25, 0))
    light.set_actor_label("TEST KEY LIGHT")
    light.set_actor_scale3d(unreal.Vector(1, 1, 1))

    sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.SkyLight, unreal.Vector(0, 0, 900), unreal.Rotator(0, 0, 0))
    sky.set_actor_label("TEST SKY LIGHT")

    player_start = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PlayerStart, unreal.Vector(0, -1500, 100), unreal.Rotator(0, 90, 0))
    player_start.set_actor_label("MIKE - TEST PLAYER START")

    # A NavMesh volume is included for future enemy/squad pathing checks.
    nav = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.NavMeshBoundsVolume, unreal.Vector(0, 0, 150), unreal.Rotator(0, 0, 0))
    nav.set_actor_label("TEST NAVMESH BOUNDS")
    nav.set_actor_scale3d(unreal.Vector(32, 32, 4))

    world = unreal.EditorLevelLibrary.get_editor_world()
    world_settings = world.get_world_settings()
    game_mode_class = unreal.load_class(None, "/Script/EndOfWorld.OWGameMode")
    if game_mode_class:
        world_settings.set_editor_property("default_game_mode", game_mode_class)
    else:
        unreal.log_warning("OWGameMode class not loaded; project default GameMode remains in effect")

    if not unreal.EditorLevelLibrary.save_current_level():
        raise RuntimeError("Failed to save test level")
    unreal.log("Saved upgrade test map: " + LEVEL_PATH)
    unreal.log_warning("This is a graybox validation map. Verify player spawn, input, UI and navmesh in UE 5.4; no playtest is implied by map generation.")

if __name__ == "__main__":
    main()
