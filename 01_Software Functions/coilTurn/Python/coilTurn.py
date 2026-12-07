# 이름      : coilTurn
# 용도      : C++ coilTurn(coilTurn.dll)의 Python wrapper, 권선수·점적률 추정
# 작성자    : Hyogeon Lee / 2026
# 사용법    : nTurn, fillFactor = coilTurn(dx, dy, awg)
# 의존성    : ../C++/coilTurn.dll (../C++/build.bat로 생성), Python 표준 라이브러리 ctypes
import ctypes
import operator
from pathlib import Path

# ponytail: Windows DLL만 지원. 다른 OS가 필요하면 확장자 분기와 빌드 스크립트 추가.
_lib = ctypes.CDLL(str(Path(__file__).resolve().parent.parent / "C++" / "coilTurn.dll"))
_lib.coilTurn.argtypes = [
    ctypes.c_double,
    ctypes.c_double,
    ctypes.c_int,
    ctypes.POINTER(ctypes.c_longlong),
    ctypes.POINTER(ctypes.c_double),
]
_lib.coilTurn.restype = ctypes.c_int

_ERRORS = {
    1: "dx and dy must be positive finite numbers (mm)",
    2: "awg must be an integer from 8 to 44",
}


def coilTurn(dx, dy, awg):
    """사각 단면 dx x dy (mm)와 AWG 규격(8~44)에 대한 (권선수, 점적률)을 반환."""
    try:
        awg = operator.index(awg)  # 정수만 허용 (24.5 같은 값은 거부)
    except TypeError:
        raise ValueError(_ERRORS[2]) from None
    if not -2**31 <= awg < 2**31:  # c_int 변환 시 잘림 방지
        raise ValueError(_ERRORS[2])
    nTurn = ctypes.c_longlong()
    fillFactor = ctypes.c_double()
    status = _lib.coilTurn(dx, dy, awg, ctypes.byref(nTurn), ctypes.byref(fillFactor))
    if status != 0:
        raise ValueError(_ERRORS[status])
    return nTurn.value, fillFactor.value
