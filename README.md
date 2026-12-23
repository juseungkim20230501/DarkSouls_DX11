# 다크소울 모작 (DarkSouls_DX11)

[![플레이 영상](https://img.youtube.com/vi/iW4vkSJ2XQU/hqdefault.jpg)](https://www.youtube.com/watch?v=iW4vkSJ2XQU)

**▶ [플레이 영상 보기](https://www.youtube.com/watch?v=iW4vkSJ2XQU)**

C++와 DirectX 11 자체 엔진으로 만든 Dark Souls: Remastered 모작입니다.
북방의 수용소 구간을 대상으로 플레이어 전투, 보스와 몬스터 AI, 충돌, 배치 툴을 혼자 구현했습니다.

| | |
|---|---|
| 기간 | 2026.04 ~ 2026.07 (1인) |
| 범위 | 엔진 · 클라이언트 · 모델 변환기 · 배치 툴 |
| 기술 | C++, DirectX 11, HLSL, ImGui, Assimp, FMOD |

> 이 프로젝트는 학습과 포트폴리오 목적의 모작이며 FromSoftware와 무관합니다.
> 원작 리소스(모델, 텍스처, 사운드)는 저장소에 포함하지 않았습니다. 그래서 저장소만으로는 실행되지 않습니다.

---

## 핵심 요약

| 주제 | 한 줄 요약 | 자세히 |
|---|---|---|
| 플레이어 전투 | 상태 77개를 표로 관리하는 FSM. 패리와 백스탭은 거리와 내적으로 판정 | [플레이어](#2-플레이어) |
| 보스 AI | 상태 클래스로 구현한 수용소의 데몬. 거리에 맞춰 공격 11종 중 선택하고, 이동은 루트 모션으로 구동 | [보스와 몬스터 AI](#3-보스와-몬스터-ai) |
| 충돌 | 맵 삼각형을 공간 그리드 해시에 등록하고 레이캐스트로 카메라 벽 충돌 처리. 부서지는 지형은 삼각형에 제거 표시만 해서 끊김 없이 반영 | [충돌](#4-충돌-공간-그리드와-레이캐스트) |
| 라이트 컬링 | 횃불 19개를 배치하자 조명 패스가 매 프레임 라이트 21개를 전부 그림. 영향 범위가 화면 밖인 포인트 라이트를 건너뛰어, 그리는 수를 위치에 따라 2~13개로 줄임 | [최적화](#5-최적화-포인트-라이트-컬링) |
| 렌더링과 툴 | G-버퍼 기반 디퍼드 셰이딩, 라이트맵, GPU 인스턴싱 파티클. ImGui 배치 툴과 FBX → 바이너리 변환기 | [구현 내용](#1-구현-내용) |

<!-- GIF 1: 패리 → 반격, 백스탭 처형 장면, 6~8초 -->
<!-- GIF 2: 보스전(공격 2~3종과 회피), 8초 -->
<!-- GIF 3: 락온 상태에서 벽 가까이 붙었을 때 카메라가 당겨지는 장면, 5초 -->

---

## 1. 구현 내용

| 분류 | 내용 |
|---|---|
| 플레이어 | 상태 77개의 FSM, 패리, 백스탭 처형, 방패 가드, 낙하 공격, 사다리, 물약 |
| 카메라 | 추적 카메라, 락온, 벽 충돌 시 당기기, 구역별 거리·각도 설정, 카메라 흔들림 |
| 보스 | 수용소의 데몬. 상태 패턴 AI, 공격 11종, 루트 모션 공격, 히트 구간 판정 |
| 몬스터 | 망자(Hollow) FSM, 종류별 행동 |
| 충돌 | 공간 그리드로 나눈 충돌 메시와 레이캐스트, AABB·OBB·Sphere 콜라이더, 팀 구분 히트 판정 |
| 애니메이션 | 크로스페이드, 루트 모션, 방패를 든 채 이동하는 상체 오버레이 |
| 렌더링 | 디퍼드 셰이딩, 포인트 라이트, 구운 라이트맵, GPU 인스턴싱 파티클 |
| 오브젝트 | 화톳불, 문 4종, 부서지는 바닥·벽·발코니, 철구, 횃불 |
| UI | HP·스태미나 게이지, 보스 게이지, 락온 표시, 메뉴, 장비창, 인벤토리 |
| 툴 | ImGui 배치 툴(몬스터, 보스, 오브젝트, HUD 배치 저장·로드), FBX → 바이너리 변환기 |

![디퍼드 렌더 타깃 디버그 화면](docs/gbuffer.png)

Debug 빌드에서 렌더 타깃을 화면 왼쪽에 띄운 모습입니다. 위에서부터 Diffuse, Normal, Shade(라이트 누적), Specular, LightMap입니다. 초록색 선은 콜라이더 디버그 표시입니다.

**코드**: [렌더 순서 `CRenderer::Draw`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Renderer.cpp#L109) · [디퍼드 셰이더](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Bin/ShaderFiles/Shader_Deferred.hlsl) · [배치 툴 `Level_Tool.cpp`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Level_Tool.cpp#L1277) · [FBX 변환기](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Converter/Private/ModelConverter.cpp#L131)

---

## 2. 플레이어

### 상태 테이블
플레이어 상태는 77개입니다. 상태마다 반복 여부, 캔슬 가능 시점, 끝난 뒤 넘어갈 상태를 표에 두고,
입력에 따른 전이는 우선순위 분기로 처리합니다. 표에 없는 상태는 기본값(반복)을 씁니다.

### 패리와 백스탭
두 판정 모두 거리와 내적으로 정합니다.

| 판정 | 조건 |
|---|---|
| 패리 | 거리 2.2 안, 플레이어 정면과 적 방향의 내적 0.3 이상, 패리 동작 진행도 0.05 ~ 0.5 구간 |
| 백스탭 | 거리 1.8 안, 플레이어 정면과 적 정면의 내적 0.97 이상(같은 쪽을 볼 때 = 등 뒤) |

### 락온 카메라
락온 대상을 향해 카메라를 돌리고, 락온 중에는 카메라 기준 높이를 올립니다.
카메라와 플레이어 사이에 벽이 있으면 레이캐스트 결과만큼 카메라를 당깁니다.

**코드**: [상태 테이블 `g_PlayerStateTable`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Player.cpp#L45) · [백스탭 판정](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Player.cpp#L165) · [패리 판정](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Player.cpp#L202) · [카메라 벽 충돌 레이캐스트](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Camera_Player.cpp#L173) · [방패 상체 오버레이](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Model.cpp#L131)

---

## 3. 보스와 몬스터 AI

보스(수용소의 데몬)는 상태 클래스로 구현했습니다: 대기, 턴, 이동, 자리 잡기, 공격, 등장, 사망.

- 플레이어와의 각도로 턴 방향과 크기를 정합니다.
- 공격 11종은 표에 발동 거리, 최소 거리, 조향 구간, 히트 구간을 둡니다.
  현재 거리에 맞는 공격을 고르고, 너무 가까우면 자리 잡기 상태로 거리를 벌립니다.
- 공격 이동은 애니메이션의 루트 모션으로 구동합니다.

**코드**: [공격 11종 표 `g_BossAttacks`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Asylum_Demon_States.cpp#L60) · [거리로 공격 선택](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Asylum_Demon_States.cpp#L183) · [턴 상태](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Asylum_Demon_States.cpp#L215)

---

## 4. 충돌: 공간 그리드와 레이캐스트

맵 충돌 메시의 삼각형을 한 변 2.0인 셀에 등록합니다.
셀 좌표 세 개를 64비트 키 하나로 묶어 해시 맵에 저장하고, 레이캐스트는 레이의 시작과 끝을 감싸는 범위의 셀만 조회합니다.
여러 셀에 걸친 삼각형은 호출 번호를 찍어 한 번만 검사합니다.

부서지는 바닥과 벽은 부서질 때 해당 삼각형을 충돌 메시에서 뺍니다.
그리드를 다시 만들면 끊김이 생겨서, 삼각형에 제거 표시만 하는 방식으로 바꿨습니다.

한계: 레이를 따라 셀을 차례로 밟는 방식이 아니어서 긴 대각선 레이는 지나지 않는 셀도 조회합니다. 성능은 측정하지 않았습니다.

**코드**: [64비트 셀 키 `Make_GridKey`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Collision.cpp#L71) · [그리드 등록 `Build_Grid`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Collision.cpp#L82) · [삼각형 제거 표시 `Remove_Triangles`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Collision.cpp#L167) · [`Raycast`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Collision.cpp#L178) · [팀 구분 히트 판정](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Hit_Manager.cpp#L28)

---

## 5. 최적화: 포인트 라이트 컬링

### 문제
맵에 횃불 19개를 배치하면서 프레임이 떨어졌습니다.
횃불 하나가 포인트 라이트 하나이고, 디퍼드 조명 패스는 라이트마다 한 번씩 화면을 그립니다.
게임 레벨의 라이트는 방향성 1개, 고정 포인트 1개, 횃불 19개로 모두 21개입니다.
그래서 횃불이 화면에 보이든 안 보이든, 라이트 21개의 조명 연산이 매 프레임 실행되고 있었습니다.

### 해결
포인트 라이트의 영향 범위는 "위치 + 범위"로 된 구입니다.
이 구가 카메라 절두체와 전혀 겹치지 않으면 그 라이트는 화면의 어떤 픽셀도 밝히지 못하므로, 조명 패스에서 건너뜁니다.

- 절두체는 매 프레임 투영 행렬로 만든 뒤 뷰 역행렬로 월드 공간에 옮겨 둡니다.
- 조명 패스는 포인트 라이트마다 구와 절두체가 겹치는지 검사하고, 겹치지 않으면 그리지 않습니다.
- 방향성 라이트는 화면 전체에 영향을 주므로 항상 그립니다.

횃불의 라이트 범위는 5.0이고, 라이트 위치만으로 검사하지 않고 범위까지 포함한 구로 검사합니다.
횃불 본체가 화면 밖에 있어도 그 빛이 화면 안의 벽이나 바닥에 닿는 경우를 놓치지 않기 위해서입니다.

### 측정
같은 자리에 서서 컬링을 끈 상태와 켠 상태를 번갈아 쟀습니다.

| 위치 | 그린 라이트 수 (끔 → 켬) | 프레임 시간 (끔 → 켬) | FPS (끔 → 켬) |
|---|---|---|---|
| 시작 감방 | 21 → 2.8 | 23.97ms → 21.22ms | 42.0 → 47.6 |
| 횃불이 많이 보이는 복도 | 21 → 13.0 | 24.86ms → 23.34ms | 40.7 → 43.6 |
| 보스방 | 21 → 9.0 | 24.02ms → 22.01ms | 42.0 → 46.0 |

- 그린 라이트 수에는 항상 그리는 방향성 라이트 1개가 포함됩니다. 켠 상태의 값이 정수가 아닌 것은 5초 동안의 평균이기 때문입니다.
- 같은 순서로 한 번 더 쟀을 때도 경향은 같았습니다. 두 번을 합치면 프레임 시간은 1.3~3.1ms 줄었고, 라이트 하나를 덜 그릴 때마다 약 0.12~0.19ms가 줄었습니다.
- 컬링을 켠 뒤에도 프레임 시간이 21~23ms인 것은 조명 패스 밖의 비용입니다. 이 측정으로 라이트가 프레임 저하의 일부였고 전부는 아니었다는 것도 확인했습니다.

측정 조건: Debug 빌드, 1280×720, AMD Ryzen 7 7735HS + Radeon 680M(내장 그래픽), 수직 동기화 꺼짐. Release 빌드로는 재지 않았습니다.

한계: 화면 안에 들어온 라이트는 여전히 라이트마다 화면 전체를 그립니다. 라이트 범위만큼만 그리는 방식으로 바꾸면 더 줄일 수 있습니다.

**코드**: [조명 패스의 컬링 `CLight_Manager::Render_Lights`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/Light_Manager.cpp#L37) · [구와 절두체 검사 `isIn_Frustum_World`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/PipeLine.cpp#L85) · [절두체 갱신](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Private/PipeLine.cpp#L80) · [횃불 라이트 생성 `CTorch::Ready_Light`](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Client/Private/Torch.cpp#L102) · [포인트 라이트 셰이딩](https://github.com/juseungkim20230501/DarkSouls_DX11/blob/a3f0cd791a3b416b3ada6767999fb3e6a973021f/Engine/Bin/ShaderFiles/Shader_Deferred.hlsl#L149)

---

## 6. 프로젝트 구조

```
Engine/     DLL. 렌더러, 모델·애니메이션, 충돌, 내비게이션, 라이트, 폰트, 사운드
Client/     게임 규칙. 플레이어, 보스, 몬스터, 오브젝트, UI, 배치 툴 레벨
Converter/  Assimp로 FBX를 읽어 엔진용 바이너리로 변환
EngineSDK/  Client가 포함하는 Engine 공개 헤더
```

Client는 `GameInstance` 하나로 엔진 기능에 접근합니다.

---

## 7. 빌드

- Visual Studio 2022, x64, `Framework.sln`
- 빌드 순서: Engine → Client
- 리소스가 없어 Client는 실행되지 않습니다.
