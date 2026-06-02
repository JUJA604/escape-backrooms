import unreal


PROJECT_FOLDERS = [
    "/Game/Maps",
    "/Game/Materials",
    "/Game/Meshes",
    "/Game/Audio",
    "/Game/Data",
]


def load_asset(path):
    asset = unreal.EditorAssetLibrary.load_asset(path)
    if not asset:
        raise RuntimeError(f"Missing asset: {path}")
    return asset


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


def spawn_cube(label, location, scale, material=None, mobility=unreal.ComponentMobility.STATIC):
    cube_mesh = load_asset("/Engine/BasicShapes/Cube.Cube")
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.StaticMeshActor, location)
    actor.set_actor_label(label)
    actor.set_actor_scale3d(scale)
    component = actor.static_mesh_component
    component.set_static_mesh(cube_mesh)
    component.set_mobility(mobility)
    if material:
        component.set_material(0, material)
    return actor


def spawn_rect_light(label, location, rotation, intensity=3600.0):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.RectLight, location, unreal.Rotator(*rotation)
    )
    actor.set_actor_label(label)
    component = actor.get_component_by_class(unreal.RectLightComponent)
    component.set_editor_property("mobility", unreal.ComponentMobility.MOVABLE)
    component.set_editor_property("intensity", intensity)
    component.set_editor_property("source_width", 240.0)
    component.set_editor_property("source_height", 24.0)
    component.set_editor_property("attenuation_radius", 900.0)
    return actor


def build_corridor_shell(materials):
    wall = materials["wall"]
    carpet = materials["carpet"]
    ceiling = materials["ceiling"]
    trim = materials["trim"]

    # Straight 18m-ish blockout corridor for art benchmarking only.
    spawn_cube("ArtTest_Floor_Carpet", unreal.Vector(0, 0, -55), unreal.Vector(9.0, 1.7, 0.08), carpet)
    spawn_cube("ArtTest_Ceiling_Tiles_Base", unreal.Vector(0, 0, 265), unreal.Vector(9.0, 1.7, 0.06), ceiling)
    spawn_cube("ArtTest_Wall_Left", unreal.Vector(0, -180, 65), unreal.Vector(9.0, 0.12, 1.3), wall)
    spawn_cube("ArtTest_Wall_Right", unreal.Vector(0, 180, 65), unreal.Vector(9.0, 0.12, 1.3), wall)
    spawn_cube("ArtTest_EndWall", unreal.Vector(930, 0, 65), unreal.Vector(0.12, 1.7, 1.3), wall)

    for index, x in enumerate(range(-780, 901, 240)):
        spawn_cube(f"WallPanel_Left_{index:02d}", unreal.Vector(x, -174, 70), unreal.Vector(0.04, 0.03, 1.12), trim)
        spawn_cube(f"WallPanel_Right_{index:02d}", unreal.Vector(x, 174, 70), unreal.Vector(0.04, 0.03, 1.12), trim)
        spawn_cube(f"CeilingTile_Seam_{index:02d}", unreal.Vector(x, 0, 259), unreal.Vector(0.035, 1.65, 0.012), trim)

    spawn_cube("Baseboard_Left", unreal.Vector(0, -166, -2), unreal.Vector(9.0, 0.05, 0.08), trim)
    spawn_cube("Baseboard_Right", unreal.Vector(0, 166, -2), unreal.Vector(9.0, 0.05, 0.08), trim)


def add_art_detail_markers(materials):
    stain = materials["stain"]
    dark_stain = materials["dark_stain"]
    paper = materials["paper"]
    metal = materials["metal"]

    # These are conservative placeholder details. Replace them with real meshes/decals later.
    spawn_cube("Wall_Stain_Left_A", unreal.Vector(-520, -171, 88), unreal.Vector(0.42, 0.012, 0.24), stain)
    spawn_cube("Wall_Stain_Right_A", unreal.Vector(-140, 171, 34), unreal.Vector(0.32, 0.012, 0.18), dark_stain)
    spawn_cube("Carpet_DampPatch_A", unreal.Vector(-300, 12, -48), unreal.Vector(0.72, 0.36, 0.01), dark_stain)
    spawn_cube("Carpet_DampPatch_B", unreal.Vector(520, -42, -48), unreal.Vector(0.56, 0.28, 0.01), stain)

    spawn_cube("Loose_Ceiling_Tile", unreal.Vector(250, 62, 246), unreal.Vector(0.62, 0.44, 0.025), paper)
    spawn_cube("Maintenance_Paper_On_Wall", unreal.Vector(610, -172, 82), unreal.Vector(0.32, 0.01, 0.24), paper)
    spawn_cube("Simple_Vent_Cover_EndWall", unreal.Vector(928, 0, 132), unreal.Vector(0.012, 0.34, 0.18), metal)


def place_lighting_and_camera():
    for index, x in enumerate([-620, -260, 100, 460, 800]):
        spawn_rect_light(f"ArtTest_RectLight_{index:02d}", unreal.Vector(x, 0, 238), (-90, 0, 0), 3300.0)
        spawn_cube(
            f"ArtTest_Fluorescent_Fixture_{index:02d}",
            unreal.Vector(x, 0, 244),
            unreal.Vector(0.7, 0.08, 0.025),
            create_material("M_ArtTest_Fixture_OffWhite", unreal.LinearColor(0.82, 0.79, 0.66, 1.0), 0.7),
        )

    fog = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.ExponentialHeightFog, unreal.Vector(0, 0, 0))
    fog.set_actor_label("ArtTest_LowFog")
    fog_component = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
    fog_component.set_editor_property("fog_density", 0.012)
    fog_component.set_editor_property("fog_height_falloff", 0.28)

    post = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PostProcessVolume, unreal.Vector(0, 0, 70))
    post.set_actor_label("ArtTest_PostProcess_BackroomsLook")
    try:
        post.set_editor_property("b_unbound", True)
    except Exception:
        post.set_editor_property("unbound", True)

    try:
        settings = post.get_editor_property("settings")
        settings.set_editor_property("b_override_auto_exposure_method", True)
        settings.set_editor_property("auto_exposure_method", unreal.AutoExposureMethod.AEM_MANUAL)
        settings.set_editor_property("b_override_auto_exposure_bias", True)
        settings.set_editor_property("auto_exposure_bias", -0.25)
        settings.set_editor_property("b_override_film_saturation", True)
        settings.set_editor_property("film_saturation", 0.68)
        post.set_editor_property("settings", settings)
    except Exception as exc:
        unreal.log_warning(f"Post process tuning skipped: {exc}")

    player_start = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PlayerStart, unreal.Vector(-760, 0, 35), unreal.Rotator(0, 0, 0)
    )
    player_start.set_actor_label("PlayerStart_CorridorArtTest")


def main():
    for folder in PROJECT_FOLDERS:
        unreal.EditorAssetLibrary.make_directory(folder)

    unreal.EditorLoadingAndSavingUtils.new_blank_map(save_existing_map=True)

    materials = {
        "wall": create_material("M_ArtTest_Wall_YellowedWallpaper", unreal.LinearColor(0.67, 0.58, 0.34, 1.0), 0.96),
        "carpet": create_material("M_ArtTest_Carpet_MutedBrown", unreal.LinearColor(0.35, 0.25, 0.16, 1.0), 0.98),
        "ceiling": create_material("M_ArtTest_Ceiling_DirtyTile", unreal.LinearColor(0.52, 0.50, 0.42, 1.0), 0.9),
        "trim": create_material("M_ArtTest_Trim_DarkPlastic", unreal.LinearColor(0.22, 0.19, 0.14, 1.0), 0.86),
        "stain": create_material("M_ArtTest_Stain_Faded", unreal.LinearColor(0.24, 0.20, 0.13, 1.0), 1.0),
        "dark_stain": create_material("M_ArtTest_Stain_Dark", unreal.LinearColor(0.09, 0.075, 0.055, 1.0), 1.0),
        "paper": create_material("M_ArtTest_Paper_Dirty", unreal.LinearColor(0.74, 0.69, 0.55, 1.0), 0.88),
        "metal": create_material("M_ArtTest_Metal_Dull", unreal.LinearColor(0.28, 0.29, 0.27, 1.0), 0.62),
    }

    build_corridor_shell(materials)
    add_art_detail_markers(materials)
    place_lighting_and_camera()

    unreal.EditorLoadingAndSavingUtils.save_map(
        unreal.EditorLevelLibrary.get_editor_world(),
        "/Game/Maps/L_Corridor_ArtTest",
    )
    unreal.log("Escape Backrooms corridor art test map generated: /Game/Maps/L_Corridor_ArtTest")


if __name__ == "__main__":
    main()
