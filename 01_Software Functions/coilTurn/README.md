# coilTurn

사각 코일 단면(`dx` × `dy`)과 AWG 규격으로 최대 권선수와 점적률을 추정합니다.

![10 mm × 5 mm 단면, AWG 24 적층 배치](images/coilTurn_layout.png)

10 mm × 5 mm 단면에 AWG 24 도선을 적층한 결과입니다 (`coilTurn(10, 5, 24)`, 175턴, 점적률 0.717).

## 구성

| 폴더 | 파일 | 내용 |
|---|---|---|
| [`MATLAB`](MATLAB) | `coilTurn.m` | 계산과 적층 배치 그림 |
| [`C++`](C++) | `coilTurn.h`, `coilTurn.cpp`, `build.bat` | 계산부 (그림 없음), C 인터페이스 DLL |
| [`Python`](Python) | `coilTurn.py`, `test_coilTurn.py` | C++ DLL을 호출하는 `ctypes` wrapper와 자체 검사 |

## 입력과 출력

| 이름 | 단위 | 내용 |
|---|---|---|
| `dx` | mm | 코일 단면 가용 폭 (양의 유한값) |
| `dy` | mm | 코일 단면 가용 높이 (양의 유한값) |
| `awg` | - | 도선 AWG 규격 (정수, 8 ~ 44) |
| `Nturn` | - | 단면에 적층 가능한 최대 권선수 추정값 |
| `fillfactor` | - | 점적률 = 베어 구리 단면적 합 / (`dx` · `dy`) |

## 계산 방법

1. 베어 구리 직경 (ASTM B258): `dBare = 0.127 · 92^((36 − awg)/39)` mm
2. 절연 외경 `dIns`: NEMA MW1000 heavy build 공칭 외경 표 (inch) × 25.4
3. 절연 외경 기준으로 세 가지 배치의 권선수를 계산하고 가장 큰 값을 채택합니다.
   - 정방형: `floor(dx/dIns) · floor(dy/dIns)`
   - 육각 (행 방향 x축): 행 간격 `dIns·√3/2`, 행 수 `1 + floor((dy − dIns)/(dIns·√3/2))`, 홀수 행 `floor(dx/dIns)`개, 짝수 행 `floor(dx/dIns − 0.5)`개
   - 육각 (행 방향 y축): 위 식에서 `dx`와 `dy`를 바꿔 계산
4. 점적률: `fillfactor = Nturn · (π/4) · dBare² / (dx · dy)`

가정: 도선은 완전한 원형 단면이며, 권선 장력에 의한 변형과 보빈·절연지 여유는 무시합니다.

## 사용법

### MATLAB

```matlab
[Nturn, fillfactor] = coilTurn(10, 5, 24);
```

적층 배치 그림은 `coilTurn.m` 안의 `option_plot`으로 켜고 끕니다.

### C++

`C++` 폴더에서 `build.bat`을 실행하면 `coilTurn.dll`이 생성됩니다. Visual Studio 또는 Build Tools의 C++ 도구(MSVC x64)가 필요합니다.

```cpp
#include "coilTurn.h"

long long nTurn;
double fillFactor;
int status = coilTurn(10.0, 5.0, 24, &nTurn, &fillFactor);  // 0 정상, 1 dx·dy 오류, 2 awg 오류
```

### Python

먼저 `C++/build.bat`으로 DLL을 빌드합니다. 추가 패키지는 필요 없습니다.

```python
from coilTurn import coilTurn

nTurn, fillFactor = coilTurn(10, 5, 24)   # 입력 범위를 벗어나면 ValueError
```

자체 검사는 `Python` 폴더에서 `python test_coilTurn.py`로 실행합니다.

## MATLAB과 C++/Python 비교

AWG 8 ~ 44 전체에 대해 370개 조건(무작위 단면 222개, 절연 외경의 정수배에 맞춘 경계 조건 148개)을 MATLAB R2026a와 대조했습니다.

| 항목 | 결과 |
|---|---|
| 권선수 불일치 | 0 / 370 |
| 점적률 비트 단위 일치 | 340 / 370 |
| 점적률 최대 상대 오차 | 6.4 × 10⁻¹⁶ |

나머지 30개 조건의 점적률 차이는 배정밀도 반올림 수준입니다.

## 제한 사항

- C++ DLL과 Python wrapper는 Windows(MSVC x64)만 지원합니다.
- 절연 외경은 heavy build 표만 포함합니다.
