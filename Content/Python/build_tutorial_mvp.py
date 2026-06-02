import unreal


PROJECT_FOLDERS = [
    "/Game/Maps",
    "/Game/Blueprints",
    "/Game/Materials",
    "/Game/Meshes",
    "/Game/Audio",
    "/Game/UI",
    "/Game/Data",
]


def load_asset(path):
    asset = unreal.EditorAssetLibrary.load_asset(path)
    if not asset:
        raise RuntimeError(f"Missing asset: {path}")
    return asset


def load_class(path):
    cls = unreal.load_class(None, path)
    if not cls:
        raise RuntimeError(f"Missing class. Compile the project first: {path}")
    return cls


def set_mesh(actor, mesh):
    components = actor.get_components_by_class(unreal.StaticMeshComponent)
    if components:
        components[0].set_static_mesh(mesh)


def spawn_cube(label, location, scale, material=None):
    cube_mesh = load_asset("/Engine/BasicShapes/Cube.Cube")
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.StaticMeshActor, location)
    actor.set_actor_label(label)
    actor.set_actor_scale3d(scale)
    component = actor.static_mesh_component
    component.set_static_mesh(cube_mesh)
    component.set_mobility(unreal.ComponentMobility.STATIC)
    if material:
        component.set_material(0, material)
    return actor


def create_material(name, color, roughness=0.92):
    asset_path = f"/Game/Materials/{name}"
    existing = unreal.EditorAssetLibrary.load_asset(asset_path)
    if existing:
        return existing

    tools = unreal.AssetToolsHelpers.get_asset_tools()
    factory = unreal.MaterialFactoryNew()
    material = tools.create_asset(name, "/Game/Materials", unreal.Material, factory)
    material.set_editor_property("blend_mode", unreal.BlendMode.BLEND_OPAQUE)

    base_color = unreal.MaterialEditingLibrary.create_material_expression(
        material, unreal.MaterialExpressionConstant4Vector, -420, -80
    )
    base_color.set_editor_property("constant", color)
    unreal.MaterialEditingLibrary.connect_material_property(
        base_color, "", unreal.MaterialProperty.MP_BASE_COLOR
    )

    roughness_node = unreal.MaterialEditingLibrary.create_material_expression(
        material, unreal.MaterialExpressionConstant, -420, 80
    )
    roughness_node.set_editor_property("r", roughness)
    unreal.MaterialEditingLibrary.connect_material_property(
        roughness_node, "", unreal.MaterialProperty.MP_ROUGHNESS
    )

    unreal.MaterialEditingLibrary.recompile_material(material)
    unreal.EditorAssetLibrary.save_loaded_asset(material)
    return material


def create_blueprint_child(name, parent_class_path):
    asset_path = f"/Game/Blueprints/{name}"
    existing = unreal.EditorAssetLibrary.load_asset(asset_path)
    if existing:
        return existing

    try:
        parent_class = load_class(parent_class_path)
        factory = unreal.BlueprintFactory()
        factory.set_editor_property("parent_class", parent_class)
        tools = unreal.AssetToolsHelpers.get_asset_tools()
        blueprint = tools.create_asset(name, "/Game/Blueprints", unreal.Blueprint, factory)
        unreal.EditorAssetLibrary.save_loaded_asset(blueprint)
        return blueprint
    except Exception as exc:
        unreal.log_warning(f"Blueprint child creation skipped for {name}: {exc}")
        return None


def create_blueprint_shells():
    create_blueprint_child("BP_PlayerCharacter", "/Script/EscapeBackrooms.EBPlayerCharacter")
    create_blueprint_child("BP_ObjectiveManager", "/Script/EscapeBackrooms.EBObjectiveManager")
    create_blueprint_child("BP_Door", "/Script/EscapeBackrooms.EBDoor")
    create_blueprint_child("BP_KeyItem", "/Script/EscapeBackrooms.EBKeyItem")
    create_blueprint_child("BP_Note", "/Script/EscapeBackrooms.EBNote")
    create_blueprint_child("BP_ExitTrigger", "/Script/EscapeBackrooms.EBExitTrigger")
    create_blueprint_child("BP_FlickerLight", "/Script/EscapeBackrooms.EBFlickerLight")


def spawn_flicker_light(label, location, rotation=(0.0, 0.0, 0.0)):
    cls = load_class("/Script/EscapeBackrooms.EBFlickerLight")
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(cls, location, unreal.Rotator(*rotation))
    actor.set_actor_label(label)
    return actor


def spawn_native_actor(class_path, label, location, rotation=(0.0, 0.0, 0.0), mesh=None):
    cls = load_class(class_path)
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(cls, location, unreal.Rotator(*rotation))
    actor.set_actor_label(label)
    if mesh:
        set_mesh(actor, mesh)
    return actor


def build_corridor(materials):
    wall = materials["wall"]
    carpet = materials["carpet"]
    ceiling = materials["ceiling"]
    trim = materials["trim"]

    # Main tutorial route: start hallway -> storage room -> locked door -> exit bend.
    floor_segments = [
        ("Floor_Start", (0, 0, -55), (6.0, 2.0, 0.08)),
        ("Floor_CornerA", (550, 350, -55), (1.6, 4.8, 0.08)),
        ("Floor_Storage", (1120, 720, -55), (3.2, 2.4, 0.08)),
        ("Floor_LockedDoor", (1680, 350, -55), (3.6, 1.8, 0.08)),
        ("Floor_Exit", (2280, -40, -55), (3.2, 2.2, 0.08)),
    ]
    for label, loc, scale in floor_segments:
        spawn_cube(label, unreal.Vector(*loc), unreal.Vector(*scale), carpet)
        spawn_cube(label.replace("Floor", "Ceiling"), unreal.Vector(loc[0], loc[1], 265), unreal.Vector(scale[0], scale[1], 0.06), ceiling)

    wall_segments = [
        ("Wall_Start_L", (0, -210, 65), (6.0, 0.12, 1.3)),
        ("Wall_Start_R", (0, 210, 65), (6.0, 0.12, 1.3)),
        ("Wall_Back", (-620, 0, 65), (0.12, 2.2, 1.3)),
        ("Wall_CornerA_L", (440, 610, 65), (0.12, 3.5, 1.3)),
        ("Wall_CornerA_R", (690, 610, 65), (0.12, 3.5, 1.3)),
        ("Wall_Storage_N", (1120, 970, 65), (3.2, 0.12, 1.3)),
        ("Wall_Storage_S", (1120, 470, 65), (3.2, 0.12, 1.3)),
        ("Wall_Storage_E", (1450, 720, 65), (0.12, 2.4, 1.3)),
        ("Wall_Locked_N", (1680, 530, 65), (3.6, 0.12, 1.3)),
        ("Wall_Locked_S", (1680, 170, 65), (3.6, 0.12, 1.3)),
        ("Wall_Exit_N", (2280, 180, 65), (3.2, 0.12, 1.3)),
        ("Wall_Exit_S", (2280, -260, 65), (3.2, 0.12, 1.3)),
        ("Wall_Exit_E", (2620, -40, 65), (0.12, 2.2, 1.3)),
    ]
    for label, loc, scale in wall_segments:
        spawn_cube(label, unreal.Vector(*loc), unreal.Vector(*scale), wall)

    for index, loc in enumerate([(200, -198, 10), (720, 585, 10), (1180, 955, 10), (1840, 515, 10), (2300, 165, 10)]):
        spawn_cube(f"Baseboard_{index:02d}", unreal.Vector(*loc), unreal.Vector(1.8, 0.04, 0.08), trim)


def place_gameplay():
    cube_mesh = load_asset("/Engine/BasicShapes/Cube.Cube")

    spawn_native_actor("/Script/EscapeBackrooms.EBObjectiveManager", "BP_ObjectiveManager_Runtime", unreal.Vector(-420, 0, 40))

    note = spawn_native_actor("/Script/EscapeBackrooms.EBNote", "BP_Note_Maintenance", unreal.Vector(260, 170, 20), (0, 0, 12), cube_mesh)
    note.set_actor_scale3d(unreal.Vector(0.7, 0.08, 0.45))

    key = spawn_native_actor("/Script/EscapeBackrooms.EBKeyItem", "BP_KeyItem_ExitKey", unreal.Vector(1160, 820, 15), (0, 0, 25), cube_mesh)
    key.set_actor_scale3d(unreal.Vector(0.18, 0.18, 0.18))

    door = spawn_native_actor("/Script/EscapeBackrooms.EBDoor", "BP_Door_LockedExit", unreal.Vector(1950, 350, 45), (0, 0, 0), cube_mesh)
    door.set_actor_scale3d(unreal.Vector(1.0, 1.0, 1.0))

    spawn_native_actor("/Script/EscapeBackrooms.EBExitTrigger", "BP_ExitTrigger_TutorialClear", unreal.Vector(2460, -40, 50))

    player_start = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(-420, 0, 35), unreal.Rotator(0, 0, 0))
    player_start.set_actor_label("PlayerStart_Tutorial")


def place_lighting_and_atmosphere():
    for index, loc in enumerate([(0, 0, 230), (560, 350, 230), (1130, 720, 230), (1720, 350, 230), (2280, -40, 230)]):
        spawn_flicker_light(f"BP_FlickerLight_{index:02d}", unreal.Vector(*loc), (-90, 0, 0))

    fog = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.ExponentialHeightFog, unreal.Vector(500, 0, 0))
    fog.set_actor_label("Atmosphere_LowBackroomsFog")
    fog_component = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
    fog_component.set_editor_property("fog_density", 0.015)
    fog_component.set_editor_property("fog_height_falloff", 0.25)

    post = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PostProcessVolume, unreal.Vector(900, 350, 70))
    post.set_actor_label("PostProcess_BackroomsLook")
    try:
        post.set_editor_property("b_unbound", True)
    except Exception:
        post.set_editor_property("unbound", True)

    try:
        settings = post.get_editor_property("settings")
        settings.set_editor_property("b_override_auto_exposure_method", True)
        settings.set_editor_property("auto_exposure_method", unreal.AutoExposureMethod.AEM_MANUAL)
        settings.set_editor_property("b_override_auto_exposure_bias", True)
        settings.set_editor_property("auto_exposure_bias", -0.15)
        settings.set_editor_property("b_override_film_saturation", True)
        settings.set_editor_property("film_saturation", 0.72)
        post.set_editor_property("settings", settings)
    except Exception as exc:
        unreal.log_warning(f"Post process tuning skipped: {exc}")


def main():
    for folder in PROJECT_FOLDERS:
        unreal.EditorAssetLibrary.make_directory(folder)

    unreal.EditorLoadingAndSavingUtils.new_blank_map(save_existing_map=True)

    materials = {
        "wall": create_material("M_Backrooms_Wall_Yellowed", unreal.LinearColor(0.72, 0.63, 0.38, 1.0)),
        "carpet": create_material("M_Backrooms_Carpet_Damp", unreal.LinearColor(0.42, 0.31, 0.18, 1.0)),
        "ceiling": create_material("M_Backrooms_Ceiling_Tile", unreal.LinearColor(0.55, 0.53, 0.45, 1.0)),
        "trim": create_material("M_Backrooms_Trim_Dirty", unreal.LinearColor(0.23, 0.20, 0.15, 1.0)),
    }

    create_blueprint_shells()
    build_corridor(materials)
    place_gameplay()
    place_lighting_and_atmosphere()

    unreal.EditorLoadingAndSavingUtils.save_map(unreal.EditorLevelLibrary.get_editor_world(), "/Game/Maps/L_Tutorial_MVP")
    unreal.log("Escape Backrooms tutorial MVP map generated: /Game/Maps/L_Tutorial_MVP")


if __name__ == "__main__":
    main()
