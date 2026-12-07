# 이름      : test_coilTurn
# 용도      : coilTurn(C++/Python)을 MATLAB coilTurn.m 기준값과 대조하는 자체 검사
# 작성자    : Hyogeon Lee / 2026
# 사용법    : python test_coilTurn.py
# 의존성    : coilTurn.py, ../C++/coilTurn.dll
import math

from coilTurn import coilTurn

# (dx, dy, awg, Nturn, fillfactor): MATLAB coilTurn.m 출력 (R2026a)
MATLAB_REFERENCE = [
    (10, 5, 24, 175, 0.716556078514927),
    (10, 5, 30, 690, 0.702779068597014),
    (3, 7, 20, 24, 0.591564847917758),
    (0.1, 0.1, 10, 0, 0.0),
    (20, 12, 18, 221, 0.757888959394252),
    (1, 1, 44, 279, 0.552897952937681),
]

for dx, dy, awg, nRef, ffRef in MATLAB_REFERENCE:
    n, ff = coilTurn(dx, dy, awg)
    assert n == nRef, (dx, dy, awg, n, nRef)
    assert math.isclose(ff, ffRef, rel_tol=1e-12, abs_tol=0.0), (dx, dy, awg, ff, ffRef)

for badArgs in [(0, 5, 24), (10, -1, 24), (math.inf, 5, 24), (math.nan, 5, 24),
                (10, 5, 7), (10, 5, 45), (10, 5, 24.5), (10, 5, 2**40)]:
    try:
        coilTurn(*badArgs)
    except ValueError:
        continue
    raise AssertionError(f"no error for {badArgs}")

print("coilTurn: all checks passed")
