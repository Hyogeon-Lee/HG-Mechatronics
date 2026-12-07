// 이름      : coilTurn
// 용도      : 사각 코일 단면과 AWG 규격으로 권선수·점적률 추정 (MATLAB coilTurn.m의 계산부)
// 작성자    : Hyogeon Lee / 2026
// 사용법    : int status = coilTurn(dx, dy, awg, &nTurn, &fillFactor);
// 의존성    : 없음 (C++11 이상)
#ifndef COILTURN_H
#define COILTURN_H

#if defined(_WIN32) && defined(COILTURN_BUILD)
#define COILTURN_API __declspec(dllexport)
#elif defined(_WIN32)
#define COILTURN_API __declspec(dllimport)
#else
#define COILTURN_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

// 입력:  dx, dy - 코일 단면 가용 폭·높이 (mm), 양의 유한값
//        awg    - 도선 AWG 규격 (8 ~ 44)
// 출력:  nTurn      - 최대 권선수 추정값
//        fillFactor - 점적률 = 베어 구리 단면적 합 / (dx * dy)
// 반환:  0 정상, 1 dx 또는 dy 범위 오류, 2 awg 범위 오류 (오류 시 출력은 변경하지 않음)
COILTURN_API int coilTurn(double dx, double dy, int awg, long long* nTurn, double* fillFactor);

#ifdef __cplusplus
}
#endif

#endif
