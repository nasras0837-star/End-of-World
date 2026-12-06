"""END OF WORLD - procedural Blender character base-mesh generator.

Run in Blender 3.6+/4.x:
  blender --background --python generate_end_of_world_characters.py

Creates a .blend scene and individual skeletal FBX exports. These are rigged
production blockout/base meshes, not finished AAA sculpted characters.
"""
import bpy, os
from mathutils import Vector

OUT = os.path.abspath(os.path.join(os.getcwd(), "END_OF_WORLD_Character_Assets"))
os.makedirs(OUT, exist_ok=True)
ROSTER = [
("Mike_Fate","M",1.82,1.00,(.58,.38,.27,1),(.025,.045,.075,1),(.05,.35,.95,1),"low_fade",(.035,.025,.02,1),"human"),
("Captain_Marshall","M",1.86,1.05,(.72,.55,.43,1),(.035,.04,.055,1),(.72,.48,.16,1),"short_silver_beard",(.58,.60,.62,1),"human"),
("Andre_Johnson","M",1.91,1.20,(.25,.12,.075,1),(.055,.045,.05,1),(.8,.12,.08,1),"close_cut",(.025,.018,.015,1),"human"),
("Marcello_Sanchez","M",1.80,.98,(.56,.34,.22,1),(.055,.05,.045,1),(.82,.57,.12,1),"short_dark",(.035,.022,.015,1),"human"),
("Hank_Wilson","M",1.84,1.13,(.70,.52,.40,1),(.035,.055,.045,1),(.18,.62,.24,1),"bald_goatee",(.18,.12,.08,1),"human"),
("Sofia_Bella","F",1.72,.92,(.83,.68,.58,1),(.045,.035,.075,1),(.58,.20,.82,1),"platinum_long",(.86,.82,.68,1),"human"),
("Nora_The_Queen","F",1.78,1.08,(.88,.78,.76,1),(.025,.025,.045,1),(.82,.025,.055,1),"dark_blue_long",(.015,.035,.16,1),"supreme"),
("Todd_Lightfield","M",1.79,.94,(.72,.55,.44,1),(.12,.14,.17,1),(.15,.55,.75,1),"professional_dark",(.10,.075,.055,1),"civilian"),
("Brood_The_Brute","M",2.18,1.55,(.72,.58,.55,1),(.045,.025,.035,1),(.72,.035,.045,1),"short_silver",(.65,.67,.70,1),"boss"),
("Artemis_The_Warrior","M",1.94,1.20,(.78,.66,.62,1),(.035,.025,.04,1),(.8,.035,.055,1),"silver_medium",(.64,.68,.72,1),"boss"),
("Hel_The_Torturer","M",1.90,1.04,(.78,.67,.66,1),(.07,.075,.085,1),(.75,.025,.045,1),"metal_top_pins",(.20,.20,.22,1),"boss"),
("Cruel_The_Executioner","M",1.96,1.16,(.76,.63,.60,1),(.045,.025,.04,1),(.72,.035,.055,1),"long_green",(.025,.30,.10,1),"boss"),
("Oblivion","M",2.48,1.34,(.35,.30,.31,1),(.012,.012,.018,1),(.78,.015,.035,1),"none",(.02,.02,.025,1),"supreme_ruler"),
("First_One","M",2.75,1.28,(.91,.86,.82,1),(0,0,0,1),(.82,.05,.06,1),"short_silver",(.72,.74,.78,1),"first"),
("SHE","F",2.50,1.02,(.90,.84,.82,1),(0,0,0,1),(.78,.10,.16,1),"long_silver",(.72,.74,.78,1),"first_female"),
("Supreme_Infantry","M",1.98,1.08,(.72,.62,.60,1),(.045,.035,.05,1),(.72,.025,.045,1),"close_cut",(.35,.30,.30,1),"soldier_rifleman"),
("Supreme_Heavy_Infantry","M",2.04,1.30,(.72,.62,.60,1),(.035,.03,.04,1),(.72,.025,.045,1),"close_cut",(.35,.30,.30,1),"soldier_heavy"),
("Supreme_Flanker","M",1.91,.94,(.72,.62,.60,1),(.035,.03,.04,1),(.72,.025,.045,1),"close_cut",(.35,.30,.30,1),"soldier_flanker"),
("Supreme_Specialist","M",1.96,1.02,(.72,.62,.60,1),(.035,.03,.04,1),(.72,.025,.045,1),"close_cut",(.35,.30,.30,1),"soldier_specialist"),
("Civilian_Male","M",1.78,.98,(.56,.38,.27,1),(.12,.13,.15,1),(.22,.25,.28,1),"short_dark",(.08,.05,.03,1),"civilian"),
("Civilian_Female","F",1.67,.90,(.76,.57,.45,1),(.15,.13,.12,1),(.35,.25,.18,1),"long_dark",(.06,.035,.02,1),"civilian"),
("GENESIS_Avatar","N",2.05,1.02,(.20,.27,.34,1),(.035,.06,.085,1),(.10,.65,.95,1),"none",(.02,.02,.025,1),"android"),
]

def material(name, color, metallic=0, rough=.48, emission=0, surface="generic"):
    """Create a procedural PBR blockout material with subtle surface breakup."""
    m=bpy.data.materials.new(name); m.diffuse_color=color; m.use_nodes=True
    nodes=m.node_tree.nodes; links=m.node_tree.links
    p=nodes.get("Principled BSDF")
    p.inputs["Base Color"].default_value=color
    p.inputs["Metallic"].default_value=metallic
    p.inputs["Roughness"].default_value=rough
    if emission:
        socket=p.inputs.get("Emission Color") or p.inputs.get("Emission")
        if socket: socket.default_value=color
        strength=p.inputs.get("Emission Strength")
        if strength: strength.default_value=emission
    if surface=="skin":
        subsurface=p.inputs.get("Subsurface Weight") or p.inputs.get("Subsurface")
        if subsurface: subsurface.default_value=.075
        radius=p.inputs.get("Subsurface Radius")
        if radius: radius.default_value=(1.0,.42,.24)
        scale=p.inputs.get("Subsurface Scale")
        if scale: scale.default_value=.075
        specular=p.inputs.get("Specular IOR Level") or p.inputs.get("Specular")
        if specular: specular.default_value=.32
    elif surface=="skin":
        # Keep skin micro-detail subtle and scale-appropriate: pore breakup should read in close-ups
        # without turning the procedural base mesh into a noisy or plastic surface.
        rough_noise=nodes.new("ShaderNodeTexNoise")
        rough_noise.inputs["Scale"].default_value=78
        rough_noise.inputs["Detail"].default_value=2.2
        rough_ramp=nodes.new("ShaderNodeValToRGB")
        rough_ramp.color_ramp.elements[0].position=.20
        rough_ramp.color_ramp.elements[0].color=(.54,.54,.54,1)
        rough_ramp.color_ramp.elements[1].position=.80
        rough_ramp.color_ramp.elements[1].color=(.70,.70,.70,1)
        links.new(rough_noise.outputs["Fac"],rough_ramp.inputs["Fac"])
        links.new(rough_ramp.outputs["Color"],p.inputs["Roughness"])
    elif surface=="hair":
        anisotropic=p.inputs.get("Anisotropic IOR Level") or p.inputs.get("Anisotropic")
        if anisotropic: anisotropic.default_value=.28
    elif surface=="eye":
        coat=p.inputs.get("Coat Weight") or p.inputs.get("Clearcoat")
        if coat: coat.default_value=.32
        coat_rough=p.inputs.get("Coat Roughness") or p.inputs.get("Clearcoat Roughness")
        if coat_rough: coat_rough.default_value=.08
    tex=nodes.new("ShaderNodeTexNoise")
    tex.inputs["Scale"].default_value=105 if surface=="skin" else (235 if surface=="armor" else 165)
    tex.inputs["Detail"].default_value=3.0
    tex.inputs["Roughness"].default_value=.72
    bump=nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value=.075 if surface=="skin" else (.055 if surface=="armor" else .035)
    bump.inputs["Distance"].default_value=.009 if surface=="skin" else (.006 if surface=="armor" else .003)
    links.new(tex.outputs["Fac"],bump.inputs["Height"])
    links.new(bump.outputs["Normal"],p.inputs["Normal"])
    if surface=="armor":
        # Subtle manufactured finish variation: keep the metal readable, not noisy.
        ramp=nodes.new("ShaderNodeValToRGB")
        ramp.color_ramp.elements[0].position=.18
        ramp.color_ramp.elements[0].color=(max(.05,rough-.07),)*3+(1,)
        ramp.color_ramp.elements[1].position=.82
        ramp.color_ramp.elements[1].color=(min(.95,rough+.07),)*3+(1,)
        links.new(tex.outputs["Fac"],ramp.inputs["Fac"])
        links.new(ramp.outputs["Color"],p.inputs["Roughness"])
    return m

def uv(name, loc, scale, mat, bone, parts):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=20, ring_count=12, location=loc)
    o=bpy.context.object; o.name=name; o.scale=scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    o.data.materials.append(mat); parts.append((o,bone)); return o

def rod(name,a,b,r,mat,bone,parts,r2=None):
    mid=(Vector(a)+Vector(b))*.5; d=Vector(b)-Vector(a)
    bpy.ops.mesh.primitive_cone_add(vertices=16,radius1=r,radius2=r if r2 is None else r2,depth=d.length,location=mid)
    o=bpy.context.object; o.name=name; o.rotation_mode="QUATERNION"; o.rotation_quaternion=d.to_track_quat("Z","Y")
    o.data.materials.append(mat); parts.append((o,bone)); return o

def validate_character_asset(mesh, rig, name, is_supreme):
    """Fail fast on missing mesh, rig, skin metadata, or articulated hand controls."""
    if mesh.type != "MESH" or len(mesh.data.vertices) == 0 or len(mesh.data.polygons) == 0:
        raise RuntimeError(name + ": generated body mesh is empty or invalid")
    if rig.type != "ARMATURE" or len(rig.data.bones) == 0:
        raise RuntimeError(name + ": generated armature is missing")
    if not any(mod.type == "ARMATURE" and mod.object == rig for mod in mesh.modifiers):
        raise RuntimeError(name + ": body mesh is not bound to its armature")
    required = {"root", "pelvis", "spine", "chest", "neck", "head"}
    for side in ("L", "R"):
        required.update({"upperarm."+side, "forearm."+side, "hand."+side,
                         "thigh."+side, "calf."+side, "foot."+side, "thumb."+side})
        required.update({"finger_"+str(i)+"."+side for i in range(4)})
    missing_bones = sorted(required.difference({bone.name for bone in rig.data.bones}))
    if missing_bones:
        raise RuntimeError(name + ": missing rig bones: " + ", ".join(missing_bones))
    required_groups = required - {"root"}  # root is a transform bone and intentionally has no skinned vertices
    missing_groups = sorted(required_groups.difference({group.name for group in mesh.vertex_groups}))
    if missing_groups:
        raise RuntimeError(name + ": missing weighted vertex groups: " + ", ".join(missing_groups))
    if is_supreme:
        if mesh.get("supreme_biology") != "Pale white skin; red eyes":
            raise RuntimeError(name + ": Supreme biology metadata is incorrect")
    elif "supreme_biology" in mesh:
        raise RuntimeError(name + ": non-Supreme character incorrectly tagged as Supreme")
    return True


def make(entry):
    name,gender,H,B,sk,ac,hi,hs,hc,kind=entry; s=H/1.8; b=B
    supreme_kinds=("supreme","boss","supreme_ruler","first","first_female","soldier","soldier_rifleman","soldier_heavy","soldier_flanker","soldier_specialist")
    is_supreme=kind in supreme_kinds
    # Canon: every Supreme has pale white skin and red eyes, including Oblivion and all CHAOS commanders.
    if is_supreme:
        sk=(.91,.89,.87,1)
    skin=material(name+"_Skin",sk,0,.62,surface="skin"); armor=material(name+"_Armor",ac,.72,.29,surface="armor")
    accent=material(name+"_Accent",hi,.45,.28,.35); hair=material(name+"_Hair",hc,.02,.48,surface="hair")
    dark=material(name+"_Undersuit",(.018,.022,.03,1),.18,.55)
    metal=material(name+"_Metal",(.22,.25,.29,1),.8,.24)
    eye=material(name+"_Sclera",(.78,.76,.72,1),0,.22,surface="eye")
    iris_color=(.92,.008,.018,1) if is_supreme else (.035,.22,.48,1)
    iris=material(name+"_Iris",iris_color,.08,.18,.85 if is_supreme else .08,"eye")
    pupil=material(name+"_Pupil",(.004,.006,.009,1),.05,.12)
    P=[]; hip=.53*H; waist=.58*H; chest=.69*H; shoulder=.76*H; neck=.82*H; head=.90*H
    tw=.205*b*s; sw=.27*b*s; limb=.065*b*s
    uv(name+"_Pelvis",(0,0,hip),(.15*b*s,.105*s,.105*s),dark,"pelvis",P)
    uv(name+"_Abdomen",(0,0,waist),(.145*b*s,.10*s,.15*s),dark,"spine",P)
    uv(name+"_Chest",(0,0,chest),(tw,.115*s,.17*s),skin,"chest",P)
    uv(name+"_Neck",(0,0,neck),(.065*s,.065*s,.07*s),skin,"neck",P)
    uv(name+"_Head",(0,-.005*s,head),(.105*s,.095*s,.14*s),skin,"head",P)
    uv(name+"_Jaw",(0,-.018*s,head-.065*s),(.078*s,.078*s,.055*s),skin,"head",P)
    for side in (-1,1):
        uv(name+"_Ear",(side*.105*s,0,head),(.022*s,.027*s,.04*s),skin,"head",P)
        uv(name+"_Eye",(side*.041*s,-.091*s,head+.012*s),(.018*s,.009*s,.012*s),eye,"head",P)
        uv(name+"_Iris",(side*.041*s,-.099*s,head+.012*s),(.008*s,.0035*s,.008*s),iris,"head",P)
        uv(name+"_Pupil",(side*.041*s,-.102*s,head+.012*s),(.0035*s,.0018*s,.0045*s),pupil,"head",P)
        uv(name+"_Brow",(side*.042*s,-.092*s,head+.033*s),(.026*s,.012*s,.009*s),hair,"head",P)
        # Separate upper/lower eyelid arcs frame the eye and keep the red iris readable.
        ex=side*.041*s
        rod(name+"_UpperEyelid_Outer",(ex-side*.019*s,-.101*s,head+.018*s),(ex,-.103*s,head+.024*s),.0038*s,skin,"head",P,.0032*s)
        rod(name+"_UpperEyelid_Inner",(ex,-.103*s,head+.024*s),(ex+side*.019*s,-.101*s,head+.018*s),.0032*s,skin,"head",P,.0038*s)
        rod(name+"_LowerEyelid_Outer",(ex-side*.019*s,-.100*s,head+.005*s),(ex,-.102*s,head+.001*s),.0032*s,skin,"head",P,.0028*s)
        rod(name+"_LowerEyelid_Inner",(ex,-.102*s,head+.001*s),(ex+side*.019*s,-.100*s,head+.005*s),.0028*s,skin,"head",P,.0032*s)
        uv(name+"_Cheekbone",(side*.055*s,-.078*s,head-.035*s),(.035*s,.025*s,.028*s),skin,"head",P)
        x=side*sw; suf="L" if side>0 else "R"
        uv(name+"_Shoulder",(x,0,shoulder),(.095*b*s,.105*s,.10*s),skin,"upperarm."+suf,P)
        rod(name+"_UpperArm",(x,0,shoulder-.04*s),(side*(sw+.02*s),0,.56*H),limb,skin,"upperarm."+suf,P,limb*.82)
        uv(name+"_Elbow",(side*(sw+.02*s),0,.56*H),(limb*.9,)*3,skin,"forearm."+suf,P)
        rod(name+"_Forearm",(side*(sw+.02*s),0,.56*H),(side*(sw+.04*s),-.005*s,.43*H),limb*.8,skin,"forearm."+suf,P,limb*.58)
        # Hand blockout: palm, four separated tapered fingers, knuckles, and an opposing thumb.
        # All components share the hand bone for a stable first-pass rig; finger bones are a later rigging pass.
        hx=side*(sw+.04*s); hz=.415*H
        uv(name+"_Palm",(hx,-.012*s,hz),(.036*s,.025*s,.043*s),skin,"hand."+suf,P)
        for fi,fx in enumerate((-.022,-.007,.008,.022)):
            finger_x=hx+fx*s
            finger_len=(.052,.061,.058,.047)[fi]*H/1.8
            finger_bone="finger_"+str(fi)+"."+suf
            finger_end=(finger_x+side*fx*.12,-.034*s,hz-.025*s-finger_len)
            uv(name+"_Knuckle_"+suf+"_"+str(fi),(finger_x,-.031*s,hz-.027*s),(.009*s,.009*s,.010*s),skin,finger_bone,P)
            rod(name+"_Finger_"+suf+"_"+str(fi),(finger_x,-.031*s,hz-.025*s),finger_end,.0085*s,skin,finger_bone,P,.0048*s)
            uv(name+"_Fingertip_"+suf+"_"+str(fi),finger_end,(.0055*s,.006*s,.007*s),skin,finger_bone,P)
        thumb_start=(hx-side*.027*s,-.018*s,hz+.004*s)
        thumb_end=(hx-side*.061*s,-.035*s,hz-.035*s)
        rod(name+"_Thumb_"+suf,thumb_start,thumb_end,.012*s,skin,"thumb."+suf,P,.006*s)
        uv(name+"_ThumbTip_"+suf,thumb_end,(.007*s,.007*s,.008*s),skin,"thumb."+suf,P)
        lx=side*.09*b*s
        uv(name+"_Thigh",(lx,0,.39*H),(.085*b*s,.095*s,.16*s),skin,"thigh."+suf,P)
        uv(name+"_Knee",(lx,-.004*s,.27*H),(.065*s,.07*s,.065*s),skin,"calf."+suf,P)
        rod(name+"_Calf",(lx,0,.27*H),(lx,-.01*s,.095*H),.058*b*s,skin,"calf."+suf,P,.043*s)
        uv(name+"_Boot",(lx,-.035*s,.055*H),(.07*s,.13*s,.055*s),armor if kind!="civilian" else dark,"foot."+suf,P)
    # Subtle facial landmarks break the featureless mannequin look in the base-mesh stage.
    uv(name+"_NoseBridge",(0,-.096*s,head-.018*s),(.018*s,.022*s,.045*s),skin,"head",P)
    uv(name+"_NoseTip",(0,-.115*s,head-.052*s),(.024*s,.022*s,.018*s),skin,"head",P)
    uv(name+"_UpperLip",(0,-.101*s,head-.083*s),(.032*s,.012*s,.009*s),skin,"head",P)
    uv(name+"_LowerLip",(0,-.099*s,head-.095*s),(.029*s,.012*s,.008*s),skin,"head",P)
    uv(name+"_Chin",(0,-.075*s,head-.112*s),(.045*s,.025*s,.025*s),skin,"head",P)
    # Additional facial planes: nose wings, subtle nostril recess guides, philtrum,
    # jaw-angle masses and brow ridges. These are sculpt guides, not final facial topology.
    for side in (-1,1):
        uv(name+"_NoseWing",(side*.019*s,-.108*s,head-.050*s),(.014*s,.016*s,.010*s),skin,"head",P)
        uv(name+"_NostrilGuide",(side*.014*s,-.121*s,head-.058*s),(.0045*s,.0025*s,.0035*s),dark,"head",P)
        uv(name+"_JawAngle",(side*.067*s,-.035*s,head-.088*s),(.027*s,.040*s,.043*s),skin,"head",P)
        uv(name+"_BrowRidge",(side*.041*s,-.083*s,head+.027*s),(.031*s,.020*s,.014*s),skin,"head",P)
        uv(name+"_EarTragus",(side*.101*s,-.020*s,head-.012*s),(.009*s,.012*s,.014*s),skin,"head",P)
        rod(name+"_NasolabialFold",(side*.025*s,-.100*s,head-.064*s),(side*.045*s,-.087*s,head-.091*s),.0028*s,skin,"head",P,.0018*s)
    rod(name+"_Philtrum_L",( -.007*s,-.106*s,head-.066*s),(-.004*s,-.108*s,head-.079*s),.0022*s,skin,"head",P,.0015*s)
    rod(name+"_Philtrum_R",( .007*s,-.106*s,head-.066*s),( .004*s,-.108*s,head-.079*s),.0022*s,skin,"head",P,.0015*s)
    if kind not in ("civilian","first","first_female"):
        uv(name+"_ChestPlate",(0,-.094*s,chest+.01*s),(.18*b*s,.035*s,.135*s),armor,"chest",P)
        uv(name+"_AbPlate",(0,-.088*s,waist),(.13*b*s,.025*s,.09*s),metal,"spine",P)
        for side in (-1,1):
            suf="L" if side>0 else "R"
            uv(name+"_ShoulderPlate",(side*sw,-.012*s,shoulder+.012*s),(.10*b*s,.105*s,.065*s),armor,"upperarm."+suf,P)
            uv(name+"_KneeGuard",(side*.09*b*s,-.067*s,.27*H),(.062*s,.025*s,.055*s),accent,"calf."+suf,P)
        uv(name+"_Insignia",(0,-.13*s,chest+.025*s),(.055*s,.012*s,.045*s),accent,"chest",P)
        # Layered torso/limb plates with visible overlap and articulated gaps.
        for side in (-1,1):
            suf="L" if side>0 else "R"
            uv(name+"_ClaviclePlate_"+suf,(side*.105*s,-.112*s,shoulder-.025*s),(.092*s,.027*s,.035*s),metal,"chest",P)
            uv(name+"_RibPlate_"+suf,(side*.145*s,-.092*s,waist+.045*s),(.045*s,.025*s,.085*s),armor,"spine",P)
            uv(name+"_BicepShell_"+suf,(side*(sw+.005*s),-.012*s,shoulder-.075*s),(.073*s,.079*s,.085*s),metal,"upperarm."+suf,P)
            uv(name+"_ForearmShell_"+suf,(side*(sw+.025*s),-.018*s,.495*H),(.058*s,.072*s,.105*s),armor,"forearm."+suf,P)
            uv(name+"_ThighShell_"+suf,(side*.09*b*s,-.062*s,.385*H),(.075*s,.031*s,.105*s),metal,"thigh."+suf,P)
            uv(name+"_ShinPlate_"+suf,(side*.09*b*s,-.060*s,.165*H),(.055*s,.027*s,.075*s),armor,"calf."+suf,P)
            uv(name+"_BootToe_"+suf,(side*.09*b*s,-.135*s,.055*H),(.062*s,.035*s,.035*s),metal,"foot."+suf,P)
    # Role-specific armor creates readable silhouettes while preserving humanoid anatomy.
    if kind=="soldier_heavy":
        uv(name+"_Heavy_Collar",(0,-.02*s,shoulder+.075*s),(.22*s,.12*s,.075*s),metal,"chest",P)
        for side in (-1,1):
            suf="L" if side>0 else "R"
            uv(name+"_Heavy_ShoulderShell_"+suf,(side*.25*s,-.015*s,shoulder+.015*s),(.13*s,.12*s,.105*s),armor,"upperarm."+suf,P)
            uv(name+"_Heavy_ForearmGuard_"+suf,(side*(sw+.02*s),-.035*s,.51*H),(.075*s,.09*s,.105*s),metal,"forearm."+suf,P)
            uv(name+"_Heavy_ThighPlate_"+suf,(side*.09*b*s,-.075*s,.39*H),(.085*s,.035*s,.13*s),armor,"thigh."+suf,P)
        uv(name+"_Heavy_ReactorHousing",(0,.105*s,chest),(.13*s,.065*s,.13*s),metal,"chest",P)
    elif kind=="soldier_flanker":
        for side in (-1,1):
            suf="L" if side>0 else "R"
            uv(name+"_Flanker_Slim_Shoulder_"+suf,(side*sw,-.01*s,shoulder),(.078*s,.085*s,.07*s),armor,"upperarm."+suf,P)
            rod(name+"_Flanker_Forearm_Ridge_"+suf,(side*(sw+.02*s),-.07*s,.55*H),(side*(sw+.04*s),-.07*s,.46*H),.027*s,accent,"forearm."+suf,P,.012*s)
            uv(name+"_Flanker_Hip_Plate_"+suf,(side*.14*s,-.06*s,.52*H),(.045*s,.035*s,.105*s),metal,"pelvis",P)
    elif kind=="soldier_specialist":
        uv(name+"_Specialist_Backpack",(0,.12*s,chest),(.16*s,.09*s,.17*s),metal,"chest",P)
        uv(name+"_Specialist_Sensor",(0,.19*s,chest+.11*s),(.065*s,.045*s,.055*s),accent,"chest",P)
        rod(name+"_Specialist_Antenna",(0,.19*s,chest+.14*s),(0,.19*s,chest+.29*s),.009*s,metal,"chest",P,.004*s)
    elif kind=="soldier_rifleman":
        uv(name+"_Rifleman_Chest_Rig",(0,-.13*s,chest-.055*s),(.15*s,.018*s,.035*s),metal,"chest",P)
        for side in (-1,1):
            uv(name+"_Rifleman_Ammo_Case_"+str(side),(side*.13*s,-.105*s,waist+.025*s),(.035*s,.03*s,.045*s),metal,"spine",P)
    if hs not in ("none","bald_goatee"):
        uv(name+"_HairCap",(0,.012*s,head+.085*s),(.108*s,.098*s,.065*s),hair,"head",P)
        # Low-profile swept locks add directional strand breakup without spiky silhouettes.
        for idx,xoff in enumerate((-.052,0,.052)):
            rod(name+"_SweptHairLock_"+str(idx),(xoff*.72*s,-.065*s,head+.125*s),(xoff*s,-.105*s,head+.075*s),.012*s,hair,"head",P,.0045*s)
        if "long" in hs or hs in ("platinum_long","dark_blue_long","long_green","long_dark","long_silver"):
            for side in (-1,1):
                uv(name+"_HairFlow",(side*.09*s,.015*s,head-.005*s),(.045*s,.075*s,.17*s),hair,"head",P)
                rod(name+"_RearHairLock_"+str(side),(side*.055*s,.065*s,head+.015*s),(side*.10*s,.075*s,head-.17*s),.018*s,hair,"head",P,.008*s)
        if hs=="low_fade": uv(name+"_FadeTop",(0,0,head+.09*s),(.09*s,.08*s,.025*s),hair,"head",P)
    if hs in ("short_silver","short_silver_beard","bald_goatee"):
        uv(name+"_FacialHair",(0,-.078*s,head-.075*s),(.07*s,.025*s,.035*s),hair,"head",P)
    if kind=="supreme_ruler":
        for side in (-1,1): rod(name+"_ShoulderSpike",(side*.20*s,0,shoulder),(side*.32*s,0,shoulder+.17*s),.045*s,metal,"chest",P,.002*s)
    if kind=="android":
        for side in (-1,1): uv(name+"_TempleLight",(side*.085*s,-.07*s,head+.02*s),(.012*s,)*3,accent,"head",P)
    # Assign each component's weights before joining so vertex-group data is preserved.
    for src,bn in P:
        vg=src.vertex_groups.new(name=bn)
        vg.add(list(range(len(src.data.vertices))),1.0,"REPLACE")
    bpy.ops.object.select_all(action="DESELECT")
    for o,_ in P: o.select_set(True)
    bpy.context.view_layer.objects.active=P[0][0]; bpy.ops.object.join()
    mesh=bpy.context.object; mesh.name=name+"_BodyMesh"
    ad=bpy.data.armatures.new(name+"_Skeleton"); rig=bpy.data.objects.new(name+"_Rig",ad); bpy.context.collection.objects.link(rig)
    bpy.context.view_layer.objects.active=rig; rig.select_set(True); bpy.ops.object.mode_set(mode="EDIT")
    bones={"root":((0,0,0),(0,0,.1*H),None),"pelvis":((0,0,.48*H),(0,0,.58*H),"root"),
    "spine":((0,0,.58*H),(0,0,.68*H),"pelvis"),"chest":((0,0,.68*H),(0,0,.78*H),"spine"),
    "neck":((0,0,.78*H),(0,0,.84*H),"chest"),"head":((0,0,.84*H),(0,0,H),"neck")}
    for side in ("L","R"):
        sign=1 if side=="L" else -1; x=sign*sw
        bones["upperarm."+side]=((x,0,shoulder),(sign*(sw+.02*s),0,.56*H),"chest")
        bones["forearm."+side]=((sign*(sw+.02*s),0,.56*H),(sign*(sw+.04*s),0,.43*H),"upperarm."+side)
        bones["hand."+side]=((sign*(sw+.04*s),0,.43*H),(sign*(sw+.04*s),0,.39*H),"forearm."+side)
        for fi,fx in enumerate((-.022,-.007,.008,.022)):
            finger_x=sign*(sw+.04*s)+fx*s
            finger_z=.415*H-.025*s
            finger_len=(.052,.061,.058,.047)[fi]*H/1.8
            bones["finger_"+str(fi)+"."+side]=((finger_x, -.031*s, finger_z),(finger_x+sign*fx*.12, -.034*s, finger_z-finger_len),"hand."+side)
        thumb_base=(sign*(sw+.04*s)-sign*.027*s,-.018*s,.415*H+.004*s)
        thumb_tip=(sign*(sw+.04*s)-sign*.061*s,-.035*s,.415*H-.035*s)
        bones["thumb."+side]=(thumb_base,thumb_tip,"hand."+side)
        lx=sign*.09*b*s
        bones["thigh."+side]=((lx,0,.52*H),(lx,0,.28*H),"pelvis")
        bones["calf."+side]=((lx,0,.28*H),(lx,0,.08*H),"thigh."+side)
        bones["foot."+side]=((lx,0,.08*H),(lx,-.10*s,.04*H),"calf."+side)
    for bn,(h,t,parent) in bones.items():
        bone=ad.edit_bones.new(bn); bone.head=h; bone.tail=t
        if parent: bone.parent=ad.edit_bones[parent]
    bpy.ops.object.mode_set(mode="OBJECT")
    mod=mesh.modifiers.new("Character_Skeleton","ARMATURE"); mod.object=rig; mesh.parent=rig
    coll=bpy.data.collections.new(name); bpy.context.scene.collection.children.link(coll)
    for obj in (mesh,rig):
        for c in list(obj.users_collection): c.objects.unlink(obj)
        coll.objects.link(obj)
    mesh["character_name"]=name
    if is_supreme:
        mesh["supreme_biology"]="Pale white skin; red eyes"
        mesh["skin_palette"]=(.91,.89,.87,1)
        mesh["eye_iris_palette"]=(.92,.008,.018,1)
    mesh["production_stage"]="Rigged procedural base mesh; sculpt, retopo, facial rig, UV and texture polish required"
    validate_character_asset(mesh,rig,name,is_supreme)
    bpy.ops.object.select_all(action="DESELECT"); rig.select_set(True); mesh.select_set(True); bpy.context.view_layer.objects.active=rig
    bpy.ops.export_scene.fbx(filepath=os.path.join(OUT,name+".fbx"),use_selection=True,object_types={"ARMATURE","MESH"},apply_unit_scale=True,add_leaf_bones=False,bake_anim=False)

bpy.ops.object.select_all(action="SELECT"); bpy.ops.object.delete(use_global=False)
for row in ROSTER: make(row)
bpy.context.scene["project"]="END OF WORLD"
bpy.context.scene["asset_status"]="Procedural rigged base meshes; artist refinement and UE5.4 validation required"
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(OUT,"END_OF_WORLD_Character_Roster.blend"))
print("Generated",len(ROSTER),"character base meshes at",OUT)
