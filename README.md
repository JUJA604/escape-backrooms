# Escape Backrooms

Unreal Engine 5.7.4 기반 백룸 튜토리얼 MVP 프로젝트입니다.

## 1차 MVP 목표

- 싱글 전용 5~8분 튜토리얼 레벨
- 시작 지점에서 탐색, 단서 확인, 열쇠 획득, 잠긴 문 개방, 출구 도달까지 한 번의 루프 완성
- `Escape the Backrooms`는 복제 대상이 아니라 모델링 밀도, 조명, 재질, 공간 반복감의 기준점으로만 사용
- 무료 에셋 우선, 1080p 60fps에 가까운 중급 게이밍 PC 기준

## 현재 구현 상태

- UE 5.7 프로젝트 파일과 기본 Config 추가
- Git LFS 대상 확장자 설정
- First Person 튜토리얼용 C++ 런타임 클래스 추가
- 상호작용 인터페이스, 플레이어, 목표 관리자, 문, 열쇠, 노트, 출구 트리거, 깜빡이는 조명 구현
- 에디터 Python 스크립트로 `/Game/Blueprints/BP_*` 기본 자산과 `/Game/Maps/L_Tutorial_MVP` 생성 가능
- 별도 복도 아트 기준 맵 `/Game/Maps/L_Corridor_ArtTest` 생성 가능

## 실행 순서

1. Unreal Engine 5.7.4에서 `EscapeBackrooms.uproject`를 연다.
2. 에디터가 C++ 빌드를 요청하면 빌드한다.
3. 에디터에서 `Tools > Execute Python Script`를 선택한다.
4. `Content/Python/build_tutorial_mvp.py`를 실행한다.
5. `/Game/Maps/L_Tutorial_MVP`를 열고 Play In Editor로 테스트한다.

생성된 `BP_*` 자산은 C++ 기본 동작 위에 메시, 머티리얼, 사운드, 연출을 조정하기 위한 블루프린트 껍데기입니다.

## 복도 아트 테스트 맵

튜토리얼 맵과 별개로 모델링/재질/조명 기준을 잡고 싶다면 `Content/Python/build_corridor_art_test.py`를 실행합니다.
이 스크립트는 `/Game/Maps/L_Corridor_ArtTest`를 생성합니다.

이 맵은 게임플레이 검증용이 아니라, 복도 하나의 아트 퀄리티 기준을 먼저 확정하기 위한 공간입니다.
자세한 기준은 `Docs/CORRIDOR_ART_TEST.md`를 참고합니다.

## 조작

- `WASD`: 이동
- `Mouse`: 시점 이동
- `E`: 상호작용
- `F`: 손전등 켜기/끄기

## 1차 완료 기준

- 새 게임 시작 후 튜토리얼 클리어 화면까지 도달
- 필수 아이템 없이 잠긴 문이 열리지 않음
- 노트, 열쇠, 문, 출구 상호작용이 정상 동작
- 백룸 분위기를 위한 반복 복도, 누런 벽지, 낮은 채도, 형광등 깜빡임 반영
