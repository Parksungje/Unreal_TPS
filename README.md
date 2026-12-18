# Unreal TPS

Unreal Engine 5 C++로 만든 **3인칭 슈팅(TPS) 기본기 연습 프로젝트**입니다.
캐릭터 이동부터 무기 장착, 발사, 재장전, 적 캐릭터까지 C++로 직접 구현했습니다.

> 스크린샷/플레이 영상: 추가 예정

## 구현 내용

- **캐릭터**: Enhanced Input 기반 이동·시점 회전·달리기·더블 점프, 스프링암 3인칭 카메라
- **무기**: 소켓에 무기 장착, 라인 트레이스/투사체 두 가지 발사 방식, 연사 타이머, 탄약과 재장전
- **투사체**: 탄환 액터와 피격 이펙트
- **애니메이션**: 이동 블렌드 애님 인스턴스, 발사·재장전 몽타주
- **적**: 적 캐릭터와 전용 애님 인스턴스
- **게임 모드**: 기본 폰과 컨트롤러 설정

## 기술 스택

- Unreal Engine 5.4, C++
- Enhanced Input, Animation Blueprint / Montage

## 폴더 구조

```
Source/TPS/
├── Character/     ATPSCharacter (입력, 카메라, 이동)
├── Combat/        UTPSCombatComponent (무기 장착, 발사, 재장전)
├── Weapon/        AWeapon (발사 방식, 탄약), ABullet
├── Animation/     플레이어·적 AnimInstance
├── Private/Enemy/ ATPSEnemy
└── System/        ATPSGameMode
Content/
├── BluePrints/    캐릭터·무기·적·게임모드 블루프린트
├── Input/         Input Action, Mapping Context
├── Animation/     몽타주, 애님 블루프린트
└── Maps/DevMap    테스트 맵
```

## 실행 방법

1. `TPS.uproject`를 우클릭해 **Generate Visual Studio project files**를 실행합니다.
2. 생성된 솔루션을 Visual Studio에서 빌드하거나 `TPS.uproject`를 바로 엽니다. (UE 5.4)
3. `Content/Maps/DevMap`을 열고 Play 합니다.

| 입력 | 동작 |
| --- | --- |
| WASD / 마우스 | 이동 / 시점 |
| Space | 점프 (2단) |
| Shift | 달리기 |
| 좌클릭 | 발사 |
| R | 재장전 |
