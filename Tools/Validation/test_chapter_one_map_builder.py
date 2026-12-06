"""Exercise the Chapter 1 Unreal Editor map builder with a deterministic editor stub.

This verifies Python orchestration and expected actor/configuration calls only.
It does not emulate Unreal reflection, component registration, navigation, rendering,
or gameplay; those still require the actual Unreal Editor.
"""
import runpy
import sys
import types
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
MAP_BUILDER = ROOT / "Tools" / "Editor" / "Create-ChapterOneGrayboxMap.py"


class FakeComponent:
    def __init__(self):
        self.calls = []

    def __getattr__(self, name):
        def record(*args, **kwargs):
            self.calls.append((name, args, kwargs))
            return True
        return record


class FakeActor:
    def __init__(self, *args, **kwargs):
        self.label = ""
        self.calls = []
        self.static_mesh_component = FakeComponent()

    def __getattr__(self, name):
        def record(*args, **kwargs):
            self.calls.append((name, args, kwargs))
            return True
        return record

    def set_actor_label(self, label):
        self.label = label

    def get_actor_label(self):
        return self.label


def run_map_builder():
    actors = []
    editor_state = {"level_path": None}

    def spawn_actor(actor_class, location, rotation):
        actor = FakeActor()
        actors.append(actor)
        return actor

    def new_level(path):
        editor_state["level_path"] = path
        return True

    unreal = types.ModuleType("unreal")
    unreal.Vector = lambda *values: tuple(values)
    unreal.Rotator = lambda *values: tuple(values)
    unreal.TargetPoint = FakeActor
    unreal.StaticMeshActor = FakeActor
    unreal.PlayerStart = FakeActor
    unreal.DirectionalLight = FakeActor
    unreal.SkyLight = FakeActor
    unreal.NavMeshBoundsVolume = FakeActor
    unreal.EditorLevelLibrary = types.SimpleNamespace(
        new_level=new_level,
        spawn_actor_from_class=spawn_actor,
        get_all_level_actors=lambda: actors,
        save_current_level=lambda: True,
    )
    unreal.EditorAssetLibrary = types.SimpleNamespace(
        make_directory=lambda path: True,
        load_asset=lambda path: object(),
    )
    unreal.load_class = lambda _outer, _path: FakeActor
    unreal.log = lambda *_args, **_kwargs: None
    unreal.log_warning = lambda *_args, **_kwargs: None

    previous_unreal = sys.modules.get("unreal")
    sys.modules["unreal"] = unreal
    try:
        runpy.run_path(str(MAP_BUILDER), run_name="__main__")
    finally:
        if previous_unreal is None:
            sys.modules.pop("unreal", None)
        else:
            sys.modules["unreal"] = previous_unreal

    return actors, editor_state


def main():
    actors, state = run_map_builder()
    labels = {actor.get_actor_label() for actor in actors}
    mission_flow = next(
        actor for actor in actors
        if actor.get_actor_label() == "CHAPTER 1 - MISSION FLOW"
    )
    configured_stages = [
        name for name, _args, _kwargs in mission_flow.calls
        if name.startswith("configure_")
    ]
    expected_stages = [
        "configure_opening_city_invasion",
        "configure_civilian_rescue_stage",
        "configure_lethal_assembly_stage",
        "configure_hold_the_line_stage",
        "configure_marshall_briefing_stage",
        "configure_helicopter_fire_support_stage",
        "configure_armored_convoy_stage",
        "configure_carrier_approach_stage",
        "configure_carrier_boss_stage",
        "configure_aftermath_stage",
    ]
    if state["level_path"] != "/Game/Maps/ChapterOneGraybox":
        raise AssertionError("Map builder did not create the expected level path")
    if configured_stages != expected_stages:
        raise AssertionError(
            "Mission stages were not configured in the approved order: "
            + repr(configured_stages)
        )
    required_labels = {
        "CHAPTER 1 - CITY TO TRANSIT GRAYBOX",
        "CHAPTER 1 - COMBAT ARENA BLOCKOUT",
        "CHAPTER 1 - CARRIER APPROACH COMBAT ARENA",
        "CHAPTER 1 - INVASION CARRIER BOSS",
        "CHAPTER 1 - CHAPTER AFTERMATH TRIGGER",
        "CHAPTER 1 - NAVMESH BOUNDS",
        "MIKE - CHAPTER 1 OPENING",
    }
    missing = sorted(required_labels - labels)
    if missing:
        raise AssertionError("Map builder omitted required actors: " + ", ".join(missing))

    carrier_guard = next(
        actor for actor in actors
        if actor.get_actor_label() == "CHAPTER 1 - CARRIER APPROACH GUARD ENCOUNTER"
    )
    if not any(call[0] == "set_editor_property" and call[1][0] == "arena"
               for call in carrier_guard.calls):
        raise AssertionError("Carrier guard encounter was not assigned its dedicated arena")

    print(
        "Chapter 1 map-builder orchestration passed: "
        f"{len(actors)} actors, {len(configured_stages)} ordered mission stages."
    )
    print(
        "Note: Unreal Editor reflection, map save validity, navmesh generation, "
        "C++ integration and gameplay are not tested by this stub."
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
