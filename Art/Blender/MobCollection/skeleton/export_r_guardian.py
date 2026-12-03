"""Export the sanctuary guardian and the modular, skinned armor for the game."""
from pathlib import Path

import bpy
from mathutils import Matrix

HERE = Path(__file__).resolve().parent
STAGE = HERE / 'r_guardian'
ARMOR = 'MOB_SKELETON_R_ARMOR_'
GUARDIAN = 'MOB_SKELETON_R_GUARDIAN_'
BODY = 'MOB_SKELETON_'


def load_stage():
    bpy.ops.wm.open_mainfile(filepath=str(STAGE/'stage.blend'))
    bpy.context.scene.frame_set(26)


def export(path, objects, mode):
    bpy.ops.object.select_all(action='DESELECT')
    for obj in objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = objects[0]
    bpy.ops.export_scene.gltf(
        filepath=str(STAGE/path), export_format='GLB', use_selection=True,
        export_animations=True, export_animation_mode=mode, export_force_sampling=True,
        export_anim_slide_to_zero=True, export_extras=True,
        export_anim_scene_split_object=False,
        export_nla_strips_merged_animation_name='MOB_SKELETON_R_GUARDIAN',
        export_current_frame=mode=='SCENE')


load_stage()
bpy.context.scene.name = 'MOB_SKELETON_R_GUARDIAN'
nodes = [o for o in bpy.context.scene.objects if o.name.startswith(GUARDIAN)]
export('guardian.glb', nodes, 'SCENE')

bpy.ops.wm.open_mainfile(filepath=str(HERE/'model.blend'))
rig = bpy.data.objects[BODY+'RIG']
rig.animation_data.action = None
for bone in rig.pose.bones:
    bone.matrix_basis.identity()
bpy.context.scene.frame_set(1)
with bpy.data.libraries.load(str(STAGE/'stage.blend'), link=False) as (source, target):
    target.objects = [name for name in source.objects if name.startswith(ARMOR)]
armor = sorted(target.objects,key=lambda obj: obj.name)
for obj in armor:
    side = obj.name[-1]
    label = obj.name.removeprefix(ARMOR)[:-2]
    joint = {'BREAST':'chest','SHOULDER':f'clavicle.{side}','GAUNTLET':f'forearm.{side}',
             'HELM':'head','HIP':'hips','SHIN':f'shin.{side}'}[label]
    assert rig.data.bones.get(joint), joint
    bpy.context.scene.collection.objects.link(obj)
    obj.animation_data_clear()
    obj.matrix_basis = Matrix.Identity(4)
    obj.parent = rig
    obj.matrix_parent_inverse = Matrix.Identity(4)
    weights = obj.vertex_groups.new(name=joint)
    weights.add(list(range(len(obj.data.vertices))),1.,'REPLACE')
    skin = obj.modifiers.new('Armor skin','ARMATURE')
    skin.object = rig
bpy.data.actions.remove(bpy.data.actions[BODY+'RIG_REVIEW'])
body = [obj for obj in bpy.context.scene.objects if obj.type == 'MESH' and obj.name.startswith(BODY)]
assert len(armor)==12 and len(body)==34
export('armored.glb',[rig,*body],'ACTIONS')
