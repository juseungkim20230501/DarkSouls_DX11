"""
extract_mtd.py
Blender Scripting 탭에서 실행.
soulsstrcut 플러그인으로 임포트된 FBX 머티리얼에서
material_index -> { diffuse/normal/specular/lightmap } 매핑을 추출해
<model_name>.mtd (JSON) 로 저장.
텍스쳐 이름은 .png -> .dds 로 변환해서 저장.
"""

import bpy
import json
import os
import re

output_dir = r"C:\Users\95jus\Desktop\161기\3D\Framework\Client\Bin\Resources\Models\Map"

def classify_texture(name):
    n = name.lower()
    if n.endswith('_n.png'):
        return 'normal'
    if n.endswith('_s.png'):
        return 'specular'
    if n.endswith('_l.png') or 'lit_' in n:
        return 'lightmap'
    return 'diffuse'

def to_dds(name):
    base, _ = os.path.splitext(name)
    return base + '.dds'

# { model_name: { mat_index: { slot: tex_name } } }
mapping = {}

for mat in bpy.data.materials:
    if not mat.use_nodes:
        continue

    # soulsstrcut 머티리얼 이름 형식: [index | ... | model_name]
    m = re.search(r'\[(\d+)\s*\|.*\|\s*(\w+)\]', mat.name)
    if not m:
        continue

    mat_index  = str(int(m.group(1)))
    model_name = m.group(2)

    slots = {}
    for node in mat.node_tree.nodes:
        if node.type != 'TEX_IMAGE' or not node.image:
            continue
        slot = classify_texture(node.image.name)
        if slot not in slots:
            slots[slot] = to_dds(node.image.name)

    if not slots:
        continue

    if model_name not in mapping:
        mapping[model_name] = {}
    mapping[model_name][mat_index] = slots

for model_name, mat_map in mapping.items():
    out_path = os.path.join(output_dir, model_name + ".mtd")
    with open(out_path, 'w') as f:
        json.dump(mat_map, f, indent=2)
    print(f"[MTD] {out_path}  ({len(mat_map)} materials)")

print("[MTD] Done.")
