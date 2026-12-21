"""Write the content definition assets (decision 0032) from the values the game used before they
became data. Safe to rerun: an existing asset is updated in place.

Run headless (no window, CLAUDE.md rule 10):
    UnrealEditor-Cmd.exe Game/CombatSimulator.uproject -run=pythonscript -script=Game/Content/Python/create_content_assets.py -nullrhi -unattended -nosplash -nosound

Weapons: /Game/Data/Weapons/DA_Weapon_<Id> (UCSWeaponDefinition). The values are the built-in table
in CSWeapon.cpp (FCSWeaponData::BuiltIn); CombatSimulator.CS.Content.WeaponsMatchBuiltIn compares them.
Strike moves: /Game/Data/Moves/DA_Move_<Id> (UCSStrikeMoveDefinition), copied row for row from the
strike component's defaults (FCSStrikeMoveData::Defaults); MovesMatchDefaults compares them.
Opponent styles: /Game/Data/OpponentStyles/DA_OpponentStyle_Standard (UCSOpponentStyle) with the
default tuning (the opponent as it fought before styles); StandardStyleMatchesDefaults compares it.
Arenas: /Game/Data/Arenas/DA_Arena_<Id> (UCSArenaDefinition): the training plane and the movement gym,
the maps a run could already pick; ArenasAreData checks them.
"""

import unreal

WEAPON_DIR = "/Game/Data/Weapons"
MESH = "/Game/ThirdParty/MeleeWeaponsPack/{a}/SM_Weapon_{a}.SM_Weapon_{a}"

# id, name, asset, start, end, radius, kg, speed, effective mass, stamina (CSWeapon.cpp, BuiltIn)
WEAPONS = [
    ("rusty_pipe", "Rusty pipe", "RustyPipe", 25.9, 47.1, 4.8, 1.5, 1.0, 1.5, 1.2),
    ("nail_bat", "Nail bat", "NailBat", 42.8, 77.8, 6.0, 1.0, 1.05, 1.2, 1.1),
    ("hammer", "Hammer", "Hammer", 8.5, 18.5, 4.2, 0.7, 1.1, 0.9, 1.0),
    ("crowbar", "Crowbar", "Crowbar", 29.5, 53.7, 5.1, 1.5, 1.0, 1.5, 1.2),
    ("tire_iron", "Tire iron", "TireIron", 20.9, 30.9, 6.2, 1.0, 1.05, 1.1, 1.0),
    ("police_baton", "Police baton", "PoliceBaton", 28.5, 51.8, 4.0, 0.5, 1.15, 0.8, 0.9),
]


def load_or_create(folder, name, cls):
    path = f"{folder}/{name}"
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        return unreal.EditorAssetLibrary.load_asset(path)
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    return tools.create_asset(name, folder, cls, unreal.DataAssetFactory())


def asset_name(weapon_id):
    return "DA_Weapon_" + "".join(part.capitalize() for part in weapon_id.split("_"))


def write_weapons():
    for order, (wid, name, asset, start, end, radius, kg, speed, mass, stamina) in enumerate(WEAPONS):
        da = load_or_create(WEAPON_DIR, asset_name(wid), unreal.CSWeaponDefinition)
        data = da.get_editor_property("data")
        data.set_editor_property("id", wid)
        data.set_editor_property("display_name", name)
        data.set_editor_property("mesh", unreal.SoftObjectPath(MESH.format(a=asset)))
        data.set_editor_property("strike_start", start)
        data.set_editor_property("strike_end", end)
        data.set_editor_property("strike_radius", radius)
        data.set_editor_property("mass_kg", kg)
        data.set_editor_property("speed_scale", speed)
        data.set_editor_property("effective_mass_scale", mass)
        data.set_editor_property("stamina_scale", stamina)
        da.set_editor_property("data", data)
        da.set_editor_property("sort_order", order)
        unreal.EditorAssetLibrary.save_loaded_asset(da)
        unreal.log(f"create_content_assets: {asset_name(wid)}")


MOVE_DIR = "/Game/Data/Moves"
STYLE_DIR = "/Game/Data/OpponentStyles"
# ECSStrikeMove order, as the strike component's default Moves are.
MOVE_IDS = ["jab", "straight", "hook_lead", "hook_rear", "kick", "weapon_forehand", "weapon_backhand"]


def write_moves():
    rows = unreal.get_default_object(unreal.CSStrikeComponent).get_editor_property("moves")
    if len(rows) != len(MOVE_IDS):
        raise RuntimeError(f"expected {len(MOVE_IDS)} default moves, found {len(rows)}")
    for move_id, row in zip(MOVE_IDS, rows):
        name = "DA_Move_" + "".join(p.capitalize() for p in move_id.split("_"))
        da = load_or_create(MOVE_DIR, name, unreal.CSStrikeMoveDefinition)
        da.set_editor_property("id", move_id)
        da.set_editor_property("data", row)
        unreal.EditorAssetLibrary.save_loaded_asset(da)
        unreal.log(f"create_content_assets: {name}")


def write_styles():
    da = load_or_create(STYLE_DIR, "DA_OpponentStyle_Standard", unreal.CSOpponentStyle)
    da.set_editor_property("id", "standard")
    da.set_editor_property("display_name", "Standard")
    unreal.EditorAssetLibrary.save_loaded_asset(da)
    unreal.log("create_content_assets: DA_OpponentStyle_Standard")


ARENA_DIR = "/Game/Data/Arenas"
# id, name, map, capture cameras (docs/captures/cameras.json), order
ARENAS = [
    ("training_plane", "Training plane", "/Game/Maps/L_Plane.L_Plane",
     ["plane-overview", "tp-owner-shoulder", "tp-owner-front", "fp-owner-ahead", "fp-owner-look-down", "fp-owner-pitch-60"], 0),
    ("movement_gym", "Movement gym", "/Game/Maps/L_MovementGym.L_MovementGym",
     ["gym-overview", "gym-lane", "gym-ramps", "gym-stairs-gaps", "gym-ledges", "gym-physics-boxes", "gym-ragdoll"], 1),
]


def write_arenas():
    for aid, name, level, cameras, order in ARENAS:
        asset = "DA_Arena_" + "".join(p.capitalize() for p in aid.split("_"))
        da = load_or_create(ARENA_DIR, asset, unreal.CSArenaDefinition)
        da.set_editor_property("id", aid)
        da.set_editor_property("display_name", name)
        da.set_editor_property("map", unreal.EditorAssetLibrary.load_asset(level.split(".")[0]))
        da.set_editor_property("capture_cameras", cameras)
        da.set_editor_property("sort_order", order)
        unreal.EditorAssetLibrary.save_loaded_asset(da)
        unreal.log(f"create_content_assets: {asset}")


CHALLENGE_DIR = "/Game/Data/Challenges"
# The first challenge of the ladder, the format sample (decision 0032): one standing dummy on the
# training plane, three knockdowns, no time limit; silver under 60 s, gold under 30 s; unlocks nothing.
FIRST_STEPS_SETUP = (
    '{"version":3,"map":"L_Plane","opponentStyle":"standard","weapons":{"player":"","opponent":""},'
    '"values":{"Dummies":1,"Opponents":0,"TimeLimit":0,"KnockdownGoal":3}}'
)


def write_challenges():
    da = load_or_create(CHALLENGE_DIR, "DA_Challenge_FirstSteps", unreal.CSChallengeDefinition)
    da.set_editor_property("id", "first_steps")
    da.set_editor_property("title", "First steps")
    da.set_editor_property("briefing", "A dummy that stands still. Knock it down three times.")
    da.set_editor_property("setup_json", FIRST_STEPS_SETUP)
    da.set_editor_property("goal", unreal.CSChallengeGoal.KNOCKDOWNS)
    da.set_editor_property("goal_count", 3)
    da.set_editor_property("silver_seconds", 60.0)
    da.set_editor_property("gold_seconds", 30.0)
    da.set_editor_property("ladder_index", 0)
    unreal.EditorAssetLibrary.save_loaded_asset(da)
    unreal.log("create_content_assets: DA_Challenge_FirstSteps")


write_weapons()
write_moves()
write_styles()
write_arenas()
write_challenges()
