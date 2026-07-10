"""
batch_export_map.py
Blender Scripting 탭에서 실행.

soulstruct 플러그인으로 맵피스 FLVER들을 (다중 선택으로) 임포트해둔 상태에서 실행하면,
씬의 맵피스 오브젝트마다:
  1. <model_name>.mtd (material_index -> diffuse/normal/specular/lightmap 매핑 JSON)
  2. <model_name>.fbx (해당 오브젝트만 선택 익스포트, UV 레이어 전부 보존)
를 output_dir 에 저장한다.

이후 Converter/Bin/Convert.bat 실행하면 .bin 일괄 변환.
"""

import bpy
import json
import os
import re

output_dir = r"C:\Users\95jus\Desktop\161기\3D\Framework\Client\Bin\Resources\Models\Map"

# 맵피스 오브젝트 이름 패턴 (예: m0000B1A18, m0120B1A18)
MAP_PIECE_RE = re.compile(r'^(m\d{4}B\dA\d{2})')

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

# ---------- 1. MTD 추출 (extract_mtd.py 와 동일 로직) ----------

# { model_name: { mat_index: { slot: tex_name } } }
mapping = {}

for mat in bpy.data.materials:
    if not mat.use_nodes:
        continue

    # soulstruct 머티리얼 이름 형식: [index | ... | model_name]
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

# ---------- 2. 맵피스별 FBX 익스포트 ----------

def find_map_piece_roots():
    """씬 최상위(부모 없는) 오브젝트 중 맵피스 이름 패턴에 맞는 것들"""
    roots = {}
    for obj in bpy.data.objects:
        if obj.parent is not None:
            continue
        m = MAP_PIECE_RE.match(obj.name)
        if m:
            roots[m.group(1)] = obj
    return roots

def select_hierarchy(obj):
    obj.select_set(True)
    for child in obj.children_recursive:
        child.select_set(True)

roots = find_map_piece_roots()
print(f"[FBX] {len(roots)} map pieces found")

exported = 0
for model_name, root in sorted(roots.items()):
    bpy.ops.object.select_all(action='DESELECT')
    select_hierarchy(root)
    bpy.context.view_layer.objects.active = root

    fbx_path = os.path.join(output_dir, model_name + ".fbx")
    bpy.ops.export_scene.fbx(
        filepath=fbx_path,
        use_selection=True,
        object_types={'MESH', 'EMPTY'},
        path_mode='AUTO',   # 텍스처는 mtd 로 처리하므로 복사 안 함
        add_leaf_bones=False,
    )
    exported += 1
    print(f"[FBX] {fbx_path}")

print(f"[Done] mtd {len(mapping)}개, fbx {exported}개 -> {output_dir}")
