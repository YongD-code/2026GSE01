"""Model and stage the original Guardian of the Bone Funeral Hall in Blender."""
import json
import math
import random
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEST = HERE / 'r_guardian'
FRAMES = HERE.parents[3] / 'tmp/skeleton_r_preview'

if '--compose' not in sys.argv:
    import bmesh
    import bpy
    from mathutils import Matrix, Vector

PALETTE = {
    'Weathered ivory': ((.62,.54,.40), 0), 'Cut bone': ((.83,.73,.56), 0),
    'Bone recess': ((.28,.24,.18), 0), 'Hollow': ((.022,.035,.042), 0),
    'Oxidized teal': ((.065,.24,.23), 0), 'Spirit light': ((.065,.58,.51), 2.6),
    'Spirit edge': ((.053,.26,.25), .55), 'Linen': ((.46,.25,.105), 0),
    'Ink': ((.085,.042,.026), 0), 'Shroud': ((.068,.093,.105), 0),
    'Slate' : ((.035,.061,.071), 0), 'Slate edge': ((.077,.126,.132), 0),
}
RNG = random.Random(45)
FPS = 24
LENGTHS = (2.85, 2.80)
PARTS = []


def ease(t):
    t = max(0., min(1., t))
    return t*t*(3-2*t)


def sweep(t, keys):
    for (a, start), (b, end) in zip(keys, keys[1:]):
        if t <= b:
            return start + (end-start)*ease((t-a)/(b-a))
    return keys[-1][1]


def make_material(name, rgb, strength):
    mat = bpy.data.materials.new('Bone Hall · ' + name)
    mat.diffuse_color = (*rgb, 1)
    mat.use_nodes = True
    shader = mat.node_tree.nodes.get('Principled BSDF')
    shader.inputs['Base Color'].default_value = (*rgb, 1)
    shader.inputs['Roughness'].default_value = .86
    shader.inputs['Emission Color'].default_value = (*rgb, 1)
    shader.inputs['Emission Strength'].default_value = strength
    return mat


class Form:
    def __init__(self):
        self.verts, self.faces, self.mats = [], [], []

    def add(self, vertices, faces, colors):
        start = len(self.verts)
        self.verts.extend(vertices)
        self.faces.extend(tuple(start+i for i in face) for face in faces)
        self.mats.extend([colors]*len(faces) if isinstance(colors,str) else colors)

    def tube(self, points, radii, material, sides=7, flatten=1., accent=None):
        points = [Vector(p) for p in points]
        vertices, faces, colors = [], [], []
        for index,(at,radius) in enumerate(zip(points,radii)):
            delta = points[min(len(points)-1,index+1)] - points[max(0,index-1)]
            direction = delta.normalized()
            axis = direction.cross(Vector((1,0,0) if abs(direction.x)<.9 else (0,0,1))).normalized()
            other = direction.cross(axis)
            for side in range(sides):
                a = side * math.tau/sides
                dent = 1 + .09 * math.sin(side*2.4+index*1.8)
                vertices.append(at + radius*dent*(math.cos(a)*axis + math.sin(a)*other*flatten))
        for row in range(len(points)-1):
            for side in range(sides):
                a = row*sides+side
                b = row*sides+(side+1)%sides
                faces.append((a,b,b+sides,a+sides))
                colors.append(accent if accent and side in (1,2) and row != 0 else material)
        faces.extend((tuple(reversed(range(sides))), tuple(range(len(vertices)-sides,len(vertices)))))
        colors.extend((material,material))
        self.add(vertices,faces,colors)

    def sphere(self, center, scale, material, sides=10, rings=5):
        cx,cy,cz = center
        sx,sy,sz = scale
        vertices = [(cx,cy,cz+sz)]
        for row in range(1,rings):
            phi = math.pi*row/rings
            for side in range(sides):
                theta = (side + .28*(row%2))*math.tau/sides
                vertices.append((cx+sx*math.sin(phi)*math.cos(theta),
                                 cy+sy*math.sin(phi)*math.sin(theta),cz+sz*math.cos(phi)))
        vertices.append((cx,cy,cz-sz))
        faces = [(0,1+i,1+(i+1)%sides) for i in range(sides)]
        for row in range(rings-2):
            for side in range(sides):
                a = 1+row*sides+side
                b = 1+row*sides+(side+1)%sides
                faces.append((a,a+sides,b+sides,b))
        last = len(vertices)-1
        for side in range(sides):
            faces.append((last,last-sides+(side+1)%sides,last-sides+side))
        self.add(vertices,faces,material)

    def plate(self, edge, depth=.12, peak=None, finish='Weathered ivory'):
        # A chipped outline and raised ridge give the plate thickness in silhouette.
        edge = [Vector(x) for x in edge]
        n = len(edge)
        back = [p+Vector((0,depth,0)) for p in edge]
        center = Vector(peak) if peak else sum(edge,Vector())/n+Vector((0,-depth*.48,0))
        faces = [(2*n,i,(i+1)%n) for i in range(n)]
        faces += [(i,i+n,(i+1)%n+n,(i+1)%n) for i in range(n)]
        faces += [tuple(reversed(range(n,2*n)))]
        colors = [('Cut bone' if finish == 'Weathered ivory' and i in (1,2) else finish)
                  for i in range(n)] + ['Bone recess']*n + [finish]
        self.add(edge+back+[center],faces,colors)

    def mesh(self, name, collection, model=True):
        mesh = bpy.data.meshes.new(name)
        mesh.from_pydata(self.verts, [], self.faces)
        palette = list(PALETTE)
        for mat in MATERIALS.values():
            mesh.materials.append(mat)
        for poly, mat in zip(mesh.polygons,self.mats):
            poly.material_index = palette.index(mat)
        bm = bmesh.new()
        bm.from_mesh(mesh)
        bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
        bm.to_mesh(mesh)
        bm.free()
        mesh.calc_loop_triangles()
        obj = bpy.data.objects.new(name,mesh)
        collection.objects.link(obj)
        if model:
            obj['partIndex'] = len(PARTS)
            PARTS.append({'name':name,'index':len(PARTS),'triangles':len(mesh.loop_triangles)})
        return obj


def root(name, collection):
    node = bpy.data.objects.new(name, None)
    collection.objects.link(node)
    return node


def paper(form, x, y, z, width, length, skew):
    vertices = [(x-width/2,y,z),(x+width/2,y,z+.025),
                (x+width*.52+skew*.48,y-.06,z-length*.57),
                (x+width*.42+skew,y-.11,z-length*.98),
                (x+skew,y-.13,z-length*.9),
                (x-width*.39+skew,y-.10,z-length),
                (x-width*.47+skew*.42,y-.04,z-length*.48)]
    form.add(vertices,[(0,1,2,6),(6,2,3,4,5)],'Linen')
    for i in range(3):
        h = z-length*(.23+.13*i)
        cx = x+skew*(i+1)*.16
        form.tube([(cx-width*.25,y-.047-i*.019,h),
                   (cx+width*.2,y-.047-i*.019,h+width*.085)],
                  [width*.029,width*.024],'Ink',5)


def sculpt_guardian():
    names = ('SPINE','RIBCAGE','SKULL','JAW','SHROUD','TALISMANS')
    spine,ribs,head,jaw,shroud,tags = (Form() for _ in names)
    # Vertebrae and hipless silhouette end in an uneven fan of broken splinters.
    for i in range(12):
        z = .63+i*.455
        x = .13*math.sin(i*.46)
        y = 2.08 + .19*math.sin(i*.37)
        width = .22+i*.017
        spine.sphere((x,y,z),(width,.24+i*.011,.15),'Bone recess',9,4)
        spine.tube([(x-.04,y+.19,z),(x+.08,y+.52,z+.06),(x+.18,y+.66,z+.17)],
                   [.12,.095,.015],'Weathered ivory',6)
    for i in range(10):
        a = i*2.399
        length = .55+i%3*.18
        spine.tube([(.31*math.cos(a),2.13+.30*math.sin(a),1.1+i*.082),
                    (.47*math.cos(a),2.13+.41*math.sin(a),.71+i*.05),
                    (.63*math.cos(a),2.13+.59*math.sin(a),.71+i*.048-length*.48)],
                   [.10,.071,.012],'Spirit edge',5)
    for side in (-1,1):
        for i in range(6):
            z = 3.2+i*.49
            w = 1.05+.19*i-.18*max(0,i-3)
            ribs.tube([(side*.16,2.0,z+.18),(side*w*.62,1.97,z+.14),
                       (side*w,1.45,z-.04),(side*w*.83,.98,z-.32),
                       (side*w*.52,.78,z-.52),(side*.18,.74,z-.53)],
                      [.13,.16,.17,.142,.105,.03],'Weathered ivory',9,.8,'Cut bone')
        ribs.tube([(side*.14,.84,5.82),(side*.76,1.04,5.9),(side*1.60,1.57,6.21),
                   (side*2.06,1.90,6.11)],[.21,.19,.23,.24],
                  'Weathered ivory',8,.8,'Cut bone')
        shoulder = [(side*x,y,z) for x,y,z in
                    ((1.25,1.08,6.17),(1.43,1.21,6.57),(2.13,1.62,6.64),
                     (2.49,1.88,6.29),(2.39,1.64,5.95),(1.94,1.38,5.81))]
        ribs.plate(shoulder,.38)
        for j in range(3):
            x = side*(1.23+j*.34)
            shroud.plate([(x-.22,1.85+j*.08,5.78),(x+.29,1.93+j*.15,5.69),
                          (x+side*.25,1.98,4.35-j*.33),(x,2.31,3.48+j*.12),
                          (x-.15,2.17,3.67+j*.15)],.04,finish='Shroud')
            paper(tags,side*(1.08+j*.29),1.17+j*.18,5.82-j*.13,.23,
                  .71+j*.26,side*(.115+j*.056))
    ribs.plate([(-.34,.83,5.72),(.33,.80,5.69),(.39,.77,5.19),
                (.13,.72,4.59),(-.14,.72,4.71),(-.32,.73,5.16)],.25,
              (0,.48,5.27))
    ribs.tube([(-.19,.68,5.47),(0,.61,5.13),(.11,.66,4.93)],[.024,.04,.01],
              'Spirit light',5)

    # The skull uses large recessed eye sockets, cut cheeks and two split crown plates.
    head.sphere((0,1.79,7.19),(.88,.69,.93),'Bone recess',12,7)
    for side in (-1,1):
        def f(points):
            return [(side*x,y,z) for x,y,z in points]
        edge = f(((.055,1.10,7.78),(.24,1.14,8.15),(.50,1.39,8.26),
                  (.67,1.52,8.10),(.92,1.77,7.76),(.81,1.28,7.40),
                  (.57,1.04,7.49),(.28,.98,7.42),(.11,.96,7.53)))
        if side > 0:
            edge.pop(2)
            edge[2] = (side*.60,1.40,7.98)
        head.plate(edge,.36,(side*.39,1.04,7.85))
        head.plate(f(((.72,1.19,7.46),(.91,1.56,7.48),(.79,1.58,6.97),
                      (.49,1.06,6.81),(.23,.86,6.95),(.48,.91,7.06))),.24,
                   (side*.60,1.01,7.29))
        head.sphere((side*.41,1.050,7.31),(.236,.112,.143),'Hollow',10,6)
        head.plate(f(((.18,.965,7.32),(.42,.925,7.35),(.62,1.016,7.36),
                     (.48,.959,7.23),(.29,.947,7.25))),.05,finish='Spirit light')
        head.tube(f(((.115,1.05,7.62),(.24,1.05,7.88),(.31,1.24,8.08))),
                  [.013,.026,.007],'Spirit light',5)
        head.tube(f(((.26,.95,6.98),(.28,.84,6.78),(.33,.89,6.64))),
                  [.10,.079,.035],'Weathered ivory',7)
        jaw.tube(f(((.67,1.39,7.01),(.58,1.19,6.64),(.39,.85,6.42),
                    (.22,.72,6.38),(.04,.73,6.42))),[.115,.151,.15,.137,.11],
                 'Bone recess',8,.85,'Cut bone')
        for i in range(4):
            x = .10+i*.103
            jaw.tube(f(((x,.83+i*.035,6.42+i*.028),(x,.82+i*.038,6.59+i*.028))),
                     [.064,.032],'Weathered ivory',6)
    head.plate([(-.16,1.09,7.38),(0,.96,7.57),(.16,1.07,7.39),
                (.12,.88,6.98),(-.13,.88,6.98)],.14,finish='Bone recess')
    head.tube([(0,.86,7.12),(.04,.89,7.03),(-.045,.88,7.03)],
              [.036,.048,.02],'Hollow',5)
    return [(name,form) for name,form in zip(names,(spine,ribs,head,jaw,shroud,tags))]


def sculpt_arm(side, collection, parent):
    upper, lower, hand = Form(), Form(), Form()
    a,b = LENGTHS
    upper.tube([(0,0,0),(.015,.035,.34),(.063,.06,1.06),(-.033,0,1.85),(0,0,a)],
               [.27,.32,.235,.23,.31],'Weathered ivory',9,.83,'Cut bone')
    upper.sphere((0,0,.10),(.34,.26,.33),'Bone recess',9,4)
    for s in (-1,1):
        lower.tube([(s*.21,0,0),(s*.235,.04,.35),(s*.19,-.035,1.21),
                    (s*.175,.045,b-.22),(s*.13,0,b)],
                   [.195,.175,.143,.15,.19],'Weathered ivory',8,.86,'Cut bone')
    lower.sphere((0,0,.12),(.36,.28,.31),'Bone recess',8,4)
    hand.sphere((0,0,.34),(.51,.20,.48),'Weathered ivory',10,5)
    for i in range(4):
        x = (i-1.5)*.248
        length = (1.03,1.23,1.17,.95)[i]
        hand.tube([(x,0,.49),(x*1.22,-.04,.74),(x*1.35,-.12,length),
                   (x*1.33,-.28,length+.28),(x*1.15,-.36,length+.34)],
                  [.12,.14,.09,.063,.026],'Weathered ivory',7,.78,'Cut bone')
    hand.tube([(side*.34,0,.32),(side*.58,-.06,.44),
               (side*.68,-.18,.70),(side*.62,-.27,.83)],
              [.14,.11,.085,.025],'Weathered ivory',7)
    labels = ('UPPER_ARM','FOREARM','HAND')
    objects = []
    for label,form in zip(labels,(upper,lower,hand)):
        obj = form.mesh('MOB_SKELETON_R_GUARDIAN_'+label+'_'+('L' if side>0 else 'R'),collection)
        obj.parent = parent
        obj.rotation_mode = 'QUATERNION'
        objects.append(obj)
    return objects


def limb_pose(objects, side, raised, hit):
    shoulder = Vector((side*2.06,1.92,6.20))
    target = Vector((side*(2.23+.23*raised-.56*hit),
                     1.25-1.53*raised-2.64*hit,2.02+3.33*raised-.47*hit))
    delta = target-shoulder
    axis = delta.normalized()
    a,b = LENGTHS
    d = max(.15,min(a+b-.045,delta.length))
    first = (a*a-b*b+d*d)/(2*d)
    out = Vector((side, .13, .03))
    out = (out-axis*out.dot(axis)).normalized()
    elbow = shoulder+axis*first+out*math.sqrt(max(0.,a*a-first*first))
    wrist = shoulder+axis*d
    hand_axis = Vector((-side*.08,-.62-.21*hit,-.86+.12*hit+.42*raised)).normalized()
    for obj,pos,direction in zip(objects,(shoulder,elbow,wrist),(elbow-shoulder,wrist-elbow,hand_axis)):
        z = direction.normalized()
        y = z.cross(Vector((1,0,0))).normalized()
        x = y.cross(z)
        obj.location = pos
        obj.rotation_quaternion = Matrix((x,y,z)).transposed().to_quaternion()


def sculpt_armor(collection):
    result = []
    for side in (-1,1):
        chest, shoulder, arm, helm, hip, shin = (Form() for _ in range(6))
        def mirror(points):
            return [(side*x,y,z) for x,y,z in points]
        chest.plate(mirror(((.025,-.27,2.48),(.25,-.25,2.44),(.42,-.13,2.25),
                            (.28,-.31,2.08),(.31,-.26,1.86),(.13,-.33,1.74),
                            (.046,-.34,1.89),(.064,-.37,2.16))),.08,
                    (side*.18,-.45,2.16))
        chest.tube(mirror(((.066,-.39,2.36),(.135,-.459,2.22),(.108,-.444,2.02),
                           (.20,-.365,1.90))),[.01,.025,.016,.006],'Spirit light',5)
        shoulder.plate(mirror(((.28,-.17,2.53),(.35,-.07,2.74),(.57,.02,2.76),
                               (.71,.12,2.49),(.59,-.12,2.32),(.35,-.19,2.40))),.24)
        arm.tube(mirror(((.465,-.105,1.83),(.50,-.18,1.68),(.55,-.21,1.40))),
                  [.16,.147,.097],'Weathered ivory',8,.8,'Cut bone')
        helm.plate(mirror(((.040,-.406,3.15),(.15,-.397,3.25),(.19,-.33,3.35),
                           (.29,-.20,3.20),(.34,-.20,3.03),(.28,-.27,2.99),
                           (.20,-.396,3.06),(.07,-.45,3.05))),.066,
                   (side*.19,-.444,3.17))
        helm.plate(mirror(((.258,-.323,2.99),(.329,-.24,3.015),(.34,-.24,2.84),
                           (.269,-.32,2.71),(.203,-.364,2.75),(.251,-.313,2.87))),.05)
        hip.plate(mirror(((.035,-.180,1.54),(.185,-.16,1.58),(.31,-.082,1.48),
                          (.35,-.17,1.31),(.22,-.20,1.18),(.116,-.225,1.33))),.12,
                  (side*.197,-.244,1.45))
        shin.plate(mirror(((.15,-.19,.81),(.245,-.154,.91),(.32,-.12,.71),
                           (.307,-.063,.42),(.27,-.067,.25),(.189,-.085,.28),
                           (.161,-.10,.52))),.097,(side*.238,-.235,.66))
        paper(chest,side*.16,-.30,1.83,.115,.29,side*.064)
        for name,shape in (('BREAST',chest),('SHOULDER',shoulder),('GAUNTLET',arm),
                           ('HELM',helm),('HIP',hip),('SHIN',shin)):
            obj = shape.mesh('MOB_SKELETON_R_ARMOR_'+name+'_'+('L' if side>0 else 'R'),collection)
            result.append((obj,side))
    return result


def stage_floor(collection):
    ring, fractures, markers = Form(),Form(),Form()
    for i in range(54):
        a = i*math.tau/54
        b = (i+.94)*math.tau/54
        radius = 6.0 + .09*math.sin(i*1.59)
        ring.tube([(radius*math.cos(a),radius*math.sin(a),.031),
                   (radius*math.cos(b),radius*math.sin(b),.032)],
                  [.024,.023],'Spirit edge',5)
        if i % 3 == 0:
            points = [(math.cos(a)*r,math.sin(a)*r,.037) for r in (5.78,5.62,5.50)]
            markers.tube(points,[.025,.042,.014],'Spirit edge',5)
    for i in range(17):
        a = i*math.tau/17 + RNG.uniform(-.11,.11)
        r = RNG.uniform(.48,1.38)
        points = []
        for j in range(4):
            angle = a + RNG.uniform(-.12,.12)
            d = r + j*RNG.uniform(.19,.34)
            points.append((d*math.cos(angle),d*math.sin(angle),.052))
        fractures.tube(points,[.024,.036,.024,.004],'Spirit light',5)
    return [obj.mesh('MOB_SKELETON_R_FIELD_'+name,collection)
            for name,obj in (('BOUNDARY',ring),('FRACTURES',fractures),('MARKERS',markers))]


def strike_shapes(collection):
    hits = []
    for i, side in enumerate((-1,1)):
        ring, burst = Form(), Form()
        for j in range(22):
            a,b = j*math.tau/22,(j+.78)*math.tau/22
            radius = 1.66+.18*math.sin(2.4*j)
            ring.tube([(radius*math.cos(a), radius*math.sin(a), .047),
                       (radius*math.cos(b), radius*math.sin(b), .046)],
                      [.018,.029],'Spirit edge',5)
        for j in range(12):
            a = j*2.39996
            r = .52+j%5*.23
            end = r+.18+j%3*.19
            burst.tube([(r*math.cos(a),r*math.sin(a),.045),
                        (end*math.cos(a),end*math.sin(a),.1+j%3*.18)],
                       [.065-j%3*.01,.008],'Spirit light',5)
        suffix = f'{i+1:02}'
        notice = ring.mesh('MOB_SKELETON_R_STRIKE_WARNING_'+suffix,collection)
        impact = burst.mesh('MOB_SKELETON_R_STRIKE_BREAK_'+suffix,collection)
        for obj in (notice,impact):
            obj.location = (side*1.75,-2.30,.012)
        hits.append((notice,impact))
    return hits


def animation(guardian, arms, armor, field, strikes):
    scene = bpy.context.scene
    scene.render.fps = FPS
    scene.frame_end = 175
    for at in range(scene.frame_end):
        t = at/FPS
        frame = at+1
        lock = ease((t-.25)/.28)
        reveal = ease((t-.47)/.46)
        dissipate = ease((t-6.63)/.58)
        dip = 0.
        for strike in (2.26,4.76):
            dip = max(dip, sweep(t, ((0,0),(strike-.17,0),(strike,.43),(strike+.39,0))))
        guardian.location = (0,0,-2.65*(1-reveal)-dip-.50*dissipate)
        guardian.scale = (max(.0001,reveal*(1-dissipate)),)*3
        for prop in ('location','scale'):
            guardian.keyframe_insert(prop,frame=frame)
        for side, hit_time in ((-1,2.26),(1,4.76)):
            cock = sweep(t,((0,0),(hit_time-.63,0),(hit_time-.17,1),(hit_time,0),
                            (hit_time+.30,0),(hit_time+.48,.22),(hit_time+.76,0)))
            hit = sweep(t,((0,0),(hit_time-.16,0),(hit_time,1),(hit_time+.14,.77),
                           (hit_time+.67,0)))
            limb_pose(arms[side],side,cock,hit)
            for obj in arms[side]:
                obj.keyframe_insert('location',frame=frame)
                obj.keyframe_insert('rotation_quaternion',frame=frame)
        for index,(obj,side) in enumerate(armor):
            gather = ease((t-.22-(index%3)*.02)/.34)
            obj.location = (side*1.14*(1-gather),-.45*(1-gather),.23*(1-gather))
            obj.rotation_euler = (0,side*.16*(1-gather),side*.4*(1-gather))
            obj.scale = (max(.0001,lock*(1-dissipate)),)*3
            for prop in ('location','rotation_euler','scale'):
                obj.keyframe_insert(prop,frame=frame)
        field.scale = (max(.0001,ease((t-.39)/.43)*(1-dissipate)),)*3
        field.keyframe_insert('scale',frame=frame)
        for (notice,impact),hit_time in zip(strikes,(2.26,4.76)):
            warning = ease((t-hit_time+.45)/.16)*(1-ease((t-hit_time+.02)/.16))
            burst = ease((t-hit_time+.035)/.035)*(1-ease((t-hit_time)/.35))
            notice.scale = (max(.0001,warning),)*3
            impact.scale = (max(.0001,burst),)*3
            notice.keyframe_insert('scale',frame=frame)
            impact.keyframe_insert('scale',frame=frame)
    controls = [guardian, field, *[x for x,_ in armor], *[x for seq in arms.values() for x in seq],
                *[x for strike in strikes for x in strike]]
    for obj in controls:
        obj.animation_data.action.name = obj.name+'_TIMELINE'
    scene.frame_set(25)


def render_frames():
    sys.path.insert(0,str(HERE.parent))
    import render_previews as review
    review.set_stage(3.9,11.8)
    scene = bpy.context.scene
    scene.render.film_transparent = False
    scene.eevee.taa_render_samples = 24
    scene.view_settings.view_transform = 'AgX'
    scene.world.color = (.055,.085,.098)
    bpy.ops.mesh.primitive_plane_add(size=200,location=(0,0,-.05))
    bpy.context.object.data.materials.append(MATERIALS['Slate'])
    for name,loc,power,size,color in (
        ('Teal rim',(1.5,6,8),2450,4,(.15,.79,.74)),
        ('High key',(-5,-6,11.5),2550,4,(1,.78,.51)),
        ('Ground fill',(4,-3,3.2),140,4,(.33,.57,.62)),
        ('Skull key',(1.4,-1.8,8.7),155,2,(.73,.85,.72)),
    ):
        data = bpy.data.lights.new(name,'AREA')
        data.energy,data.shape,data.size,data.color = power,'DISK',size,color
        obj = bpy.data.objects.new(name,data)
        scene.collection.objects.link(obj)
        obj.location = loc
        obj.rotation_euler = (Vector((0,.6,4.1))-obj.location).to_track_quat('-Z','Y').to_euler()

    def shot(index,t,target,offset,scale):
        scene.render.resolution_x,scene.render.resolution_y = (
            (850,960) if index in (None,0) else (820,500))
        focus = Vector(target)
        scene.camera.location = focus+Vector(offset)
        scene.camera.rotation_euler = (focus-scene.camera.location).to_track_quat('-Z','Y').to_euler()
        scene.camera.data.ortho_scale = scale
        f = t*24
        scene.frame_set(1+int(f),subframe=f%1)
        if index is not None:
            review.render(FRAMES/f'{index}.png')

    shot(0,1.06,(0,.34,3.68),(4.5,-13,4.1),10.8)
    shot(1,.56,(0,-.22,1.70),(3.3,-8,1.25),6.08)
    shot(2,2.26,(-.65,-1.1,2.95),(-7,-12,4.8),12.6)
    shot(3,4.35,(0,.15,2.95),(5,-10,13),18.9)
    shot(None,1.06,(0,.34,3.68),(4.5,-13,4.1),10.8)
    if '--motion' in sys.argv:
        scene.render.resolution_x,scene.render.resolution_y = 520,572
        scene.eevee.taa_render_samples = 12
        for frame in range(0,73,2):
            scene.frame_set(frame+1)
            review.render(FRAMES/f'motion_{frame:03}.png')
        shot(None,1.06,(0,.34,3.68),(4.5,-13,4.1),10.8)
        scene.eevee.taa_render_samples = 24


def compose():
    from PIL import Image,ImageDraw,ImageFont
    board = Image.new('RGB',(1500,1150),'#141d22')
    draw = ImageDraw.Draw(board)
    fonts = [ImageFont.truetype('C:/Windows/Fonts/malgun.ttf',size) for size in (41,24,18)]
    draw.text((35,24),'백골의 장례당',font=fonts[0],fill='#f0e5cb')
    draw.text((38,87),'해골형 주령 R · 영역전개 모델 검토',font=fonts[1],fill='#7bd0bd')

    def panel(i,box,label):
        from PIL import ImageOps
        x,y,w,h = box
        with Image.open(FRAMES/f'{i}.png') as render:
            im = ImageOps.fit(render.convert('RGB'),(w,h),Image.Resampling.LANCZOS)
        board.paste(im,(x,y))
        draw.rectangle((x,y+h-40,x+w,y+h),fill='#19252a')
        draw.text((x+13,y+h-32),label,font=fonts[2],fill='#efe1c2')

    panel(0,(26,138,859,985),'전개 · 갑옷 뒤로 솟는 장례당의 수호령')
    panel(1,(908,138,566,315),'갑옷 결합 · 청록빛 균열과 마모된 골판')
    panel(2,(908,473,566,315),'내리치기 · 손 아래로 퍼지는 골편')
    panel(3,(908,808,566,315),'영역 범위 · 바닥에 번지는 균열과 경계')
    board.save(HERE/'skeleton_r_review.png')
    frames = []
    for path in sorted(FRAMES.glob('motion_*.png')):
        with Image.open(path) as render:
            frames.append(render.convert('RGB').quantize(colors=140))
    if frames:
        frames[0].save(HERE/'skeleton_r_opening.gif',save_all=True,
                       append_images=frames[1:]+[frames[-1]]*5,duration=83,loop=0)


if __name__ == '__main__':
    if '--compose' in sys.argv:
        compose()
    else:
        bpy.ops.wm.open_mainfile(filepath=str(HERE/'model.blend'))
        scene = bpy.context.scene
        rig = bpy.data.objects['MOB_SKELETON_RIG']
        rig.animation_data.action = None
        rig.location.y = -.15
        for joint in rig.pose.bones:
            joint.matrix_basis.identity()
        MATERIALS = {k:make_material(k,*v) for k,v in PALETTE.items()}
        collection = bpy.data.collections.new('백골의 장례당')
        scene.collection.children.link(collection)
        guardian = root('MOB_SKELETON_R_GUARDIAN_ROOT',collection)
        field = root('MOB_SKELETON_R_FIELD_ROOT',collection)
        for name,form in sculpt_guardian():
            obj = form.mesh('MOB_SKELETON_R_GUARDIAN_'+name,collection)
            obj.parent = guardian
        arms = {side:sculpt_arm(side,collection,guardian) for side in (-1,1)}
        armor = sculpt_armor(collection)
        for obj in stage_floor(collection):
            obj.parent = field
        animation(guardian,arms,armor,field,strike_shapes(collection))
        DEST.mkdir(parents=True,exist_ok=True)
        bpy.context.preferences.filepaths.save_version = 0
        render_frames()
        scene.render.filepath = '//'
        bpy.ops.wm.save_as_mainfile(filepath=str(DEST/'stage.blend'))
        (DEST/'stage.json').write_text(json.dumps({'skill':'백골의 장례당',
            'stage':'model_review', 'fps':FPS, 'strikes':[2.26,4.76],
            'parts':PARTS,'triangles':sum(p['triangles'] for p in PARTS)},
            ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
