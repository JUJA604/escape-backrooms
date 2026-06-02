# 튜토리얼 룸 평면도

이 평면도는 `Content/Python/build_tutorial_mvp.py`의 현재 좌표를 기준으로 만든 문서용 도면입니다.
실제 Unreal 실행 스크린샷이 아니며, 현재 구현된 박스 기반 프로토타입 배치를 나타냅니다.

![Tutorial Room Floor Plan](./tutorial_room_floor_plan.svg)

## 동선

1. `PlayerStart_Tutorial`에서 시작
2. 첫 복도에서 `BP_Note_Maintenance` 확인
3. 꺾이는 복도를 지나 `Storage Room`으로 이동
4. `BP_KeyItem_ExitKey` 획득
5. `BP_Door_LockedExit`로 돌아와 문 개방
6. `BP_ExitTrigger_TutorialClear` 진입 후 클리어

## 포함된 주요 오브젝트

- `BP_ObjectiveManager_Runtime`
- `BP_Note_Maintenance`
- `BP_KeyItem_ExitKey`
- `BP_Door_LockedExit`
- `BP_ExitTrigger_TutorialClear`
- `BP_FlickerLight_00` ~ `BP_FlickerLight_04`
