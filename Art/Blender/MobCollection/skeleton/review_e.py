"""Show the authored E clip, world movement and fading rib silhouette in Blender."""
import math
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
FRAMES = HERE.parents[3] / 'tmp/skeleton_e_preview'
CROUCH, TRAVEL, CLIP = 3/24, 8/24, 15/24
MODEL_SCALE = 3.31 / 86


def ease(t):
    t = max(0, min(1, t))
    return t*t*(3-2*t)


def render():
    import bpy
    from mathutils import Vector
    sys.path.insert(0, str(HERE.parent))
    import render_previews as review
    bpy.ops.wm.open_mainfile(filepath=str(HERE/'model.blend'))
    action = bpy.data.actions['MOB_SKELETON_E_SLIDE']
    rig = bpy.data.objects['MOB_SKELETON_RIG']
    rig.animation_data.action = action
    rig.animation_data.action_slot = action.slots[0]
    with bpy.data.libraries.load(str(HERE/'w_cage/model.blend'), link=False) as (src, dst):
        dst.meshes = [f'MOB_SKELETON_W_RIB_L_{i+1:02}' for i in range(3)]
    centers = [[sum((mesh.vertices[ring*7+i].co for i in range(7)), Vector()) / 7
                for ring in range(9)] for mesh in dst.meshes]
    scene = bpy.context.scene
    review.set_stage(1.45, 4.8)
    scene.eevee.taa_render_samples = 16
    scene.render.resolution_x, scene.render.resolution_y = 650, 450
    scene.render.film_transparent = False

    def surface(name, rgb, emission=0):
        mat = bpy.data.materials.new(name)
        mat.diffuse_color = (*rgb, 1)
        mat.use_nodes = True
        shader = mat.node_tree.nodes.get('Principled BSDF')
        shader.inputs['Base Color'].default_value = (*rgb, 1)
        shader.inputs['Emission Color'].default_value = (*rgb, 1)
        shader.inputs['Emission Strength'].default_value = emission
        return mat

    bpy.ops.mesh.primitive_plane_add(size=200, location=(0, 0, -.015))
    bpy.context.object.data.materials.append(surface('Preview slate', (.065, .098, .115)))
    glow = surface('Rib afterimage', (.08, .59, .49), .65)
    ghosts = []
    for pair in range(3):
        for side in (-1, 1):
            curve = bpy.data.curves.new(f'SKELETON_E_ECHO_{pair+1}_{side}', 'CURVE')
            curve.dimensions, curve.resolution_u = '3D', 6
            curve.bevel_resolution = 0
            curve.materials.append(glow)
            spline = curve.splines.new('POLY')
            spline.points.add(8)
            obj = bpy.data.objects.new(curve.name, curve)
            scene.collection.objects.link(obj)
            ghosts.append((obj, spline, pair, side))

    for index, age in enumerate((.115, .30, .72)):
        frame = min(age, CLIP) * 24
        scene.frame_set(1 + int(frame), subframe=frame%1)
        distance = 150 * ease((age - CROUCH) / TRAVEL) * MODEL_SCALE
        rig.location.y = -distance
        elapsed = age - CROUCH
        alpha = ease(elapsed/.065)*(1-ease((elapsed-.13)/.56))
        for obj, spline, pair, side in ghosts:
            obj.hide_render = alpha <= .01
            obj.data.bevel_depth = .042 * math.sqrt(alpha)
            drop = ease((elapsed-.15-pair*.065)/.47)
            for ring, (point, local) in enumerate(zip(spline.points, centers[pair])):
                back = -10 - drop*(5+pair*4)
                along = back + local.z*(.32 + pair*.02) + local.x*.28
                across = side*(([37,49,49][pair]+local.y)*(.29+drop*.16)+6*drop)
                height = max(1, (58-pair*9-local.z*.13)*(1-drop*drop))
                point.co = (across*MODEL_SCALE, -along*MODEL_SCALE, height*MODEL_SCALE, 1)
                point.radius = 1-.085*ring
        center = Vector((0, -distance*.52, 1.38))
        scene.camera.location = center + Vector((7,-4.5,3.5))
        scene.camera.rotation_euler = (center-scene.camera.location).to_track_quat('-Z','Y').to_euler()
        scene.camera.data.ortho_scale = (4.65, 6.2, 8.15)[index]
        review.render(FRAMES/f'{index}.png')


def compose():
    from PIL import Image, ImageDraw, ImageFont
    board = Image.new('RGB', (1240, 390), '#182428')
    draw = ImageDraw.Draw(board)
    title = ImageFont.truetype('C:/Windows/Fonts/malgun.ttf', 23)
    label = ImageFont.truetype('C:/Windows/Fonts/malgun.ttf', 17)
    draw.text((19,14), '해골형 주령 E · 골각쇄도', '#f4e7ce', font=title)
    for index, name in enumerate(('체중 낮추기', '전방으로 미끄러지며 잔상 생성', '자세 회복 · 출발점 잔상 붕괴')):
        x = 11 + index * 409
        with Image.open(FRAMES/f'{index}.png') as image:
            board.paste(image.convert('RGB').resize((400,277), Image.Resampling.LANCZOS), (x,58))
        draw.text((x+8, 350), name, '#d9f4eb', font=label)
    board.save(HERE/'skeleton_e_review.png')


if __name__ == '__main__':
    compose() if '--compose' in sys.argv else render()
