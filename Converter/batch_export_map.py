"""
batch_export_map.py
Blender Scripting 탭에서 실행.

soulstruct 플러그인으로 맵피스 FLVER들을 (다중 선택으로) 임포트해둔 상태에서 실행하면,
씬의 맵피스 오브젝트마다:
  1. <model_name>.mtd (material_index -> diffuse/normal/specular/lightmap
     [+ Multi 머티리얼이면 diffuse2/normal2/specular2] 매핑 JSON)
  2. <model_name>.fbx (해당 오브젝트만 선택 익스포트, UV 레이어/정점 컬러 보존)
를 output_dir 에 저장한다.

정점 컬러(알파 = Multi 머티리얼 텍스처 블렌드 가중치)가 FBX에 실려야 하므로
임포트 후 메쉬에 Color Attributes 가 있는지 확인할 것.

이후 Converter/Bin/Convert.bat 실행하면 .bin 일괄 변환.
"""

import bpy
import json
import os
import re

output_dir = r"C:\Users\95jus\Desktop\161기\3D\Framework\Client\Bin\Resources\Models\Map"

# 맵피스 오브젝트 이름 패턴 (예: m0000B1A18, m0120B1A18)
MAP_PIECE_RE = re.compile(r'^(m\d{4}B\dA\d{2})')

# soulstruct 텍스처 노드의 샘플러 이름 -> mtd 슬롯
SAMPLER_SLOT = {
    'g_diffuse':    'diffuse',
    'g_diffuse_2':  'diffuse2',
    'g_bumpmap':    'normal',
    'g_bumpmap_2':  'normal2',
    'g_specular':   'specular',
    'g_specular_2': 'specular2',
    'g_lightmap':   'lightmap',
}

def classify_texture(name):
    n = name.lower()
    if n.endswith('_n.png'):
        return 'normal'
    if n.endswith('_s.png'):
        return 'specular'
    if n.endswith('_l.png') or 'lit_' in n:
        return 'lightmap'
    return 'diffuse'

# 미사용 샘플러: 폴백이 normal 등 슬롯을 선점하지 않게 제외
SAMPLER_SKIP = {'g_detailbumpmap', 'g_bumpmap_3'}

def classify_node(node):
    """노드 이름/라벨의 샘플러 이름(g_Diffuse_2 등)으로 슬롯 판정.
    실패하면 파일명 접미사 분류로 폴백(첫 번째 세트만 구분 가능)."""
    for cand in (node.name, node.label):
        base = re.sub(r'\.\d+$', '', cand).lower()   # 중복 노드의 .001 접미사 제거
        if base in SAMPLER_SKIP or base.startswith('[no export]'):
            return None
        if base in SAMPLER_SLOT:
            return SAMPLER_SLOT[base]
    return classify_texture(node.image.name)

def to_dds(name):
    base, _ = os.path.splitext(name)
    return base + '.dds'

# ---------- 1. MTD 추출 ----------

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
        slot = classify_node(node)
        if slot is None:
            continue
        if slot in slots:
            print(f"[MTD][WARN] {mat.name}: slot '{slot}' duplicated, "
                  f"dropped {node.image.name} (node '{node.name}')")
            continue
        slots[slot] = to_dds(node.image.name)

    if not slots:
        continue

    if 'diffuse2' in slots:
        print(f"[MTD] Multi material: {mat.name}")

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
        colors_type='LINEAR',   # 정점 컬러(블렌드 가중치)를 sRGB 변환 없이 원본값 그대로
    )
    exported += 1
    print(f"[FBX] {fbx_path}")

print(f"[Done] mtd {len(mapping)}개, fbx {exported}개 -> {output_dir}")
