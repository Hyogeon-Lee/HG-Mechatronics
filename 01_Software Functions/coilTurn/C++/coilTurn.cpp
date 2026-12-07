// 이름      : coilTurn
// 용도      : 사각 코일 단면과 AWG 규격으로 권선수·점적률 추정 (MATLAB coilTurn.m의 계산부)
// 작성자    : Hyogeon Lee / 2026
// 사용법    : int status = coilTurn(dx, dy, awg, &nTurn, &fillFactor);
// 의존성    : 없음 (C++11 이상)
#include "coilTurn.h"

#include <algorithm>
#include <cmath>

namespace {

const double kPi = 3.14159265358979323846;
const int kAwgMin = 8;
const int kAwgMax = 44;

// NEMA MW1000 heavy build 에나멜 절연 공칭 외경 (inch), AWG 8 ~ 44
const double kHeavyBuildOdInch[] = {
    0.1324, 0.1181, 0.1054, 0.0941, 0.0840, 0.0750, 0.0670, 0.0599,  // AWG  8-15
    0.0534, 0.0478, 0.0426, 0.0382, 0.0341, 0.0306, 0.0273, 0.0244,  // AWG 16-23
    0.0218, 0.0195, 0.0174, 0.0156, 0.0139, 0.0126, 0.0112, 0.0100,  // AWG 24-31
    0.0091, 0.0081, 0.0072, 0.0064, 0.0058, 0.0052, 0.0047, 0.0041,  // AWG 32-39
    0.0037, 0.0033, 0.0030, 0.0026, 0.0024};                         // AWG 40-44

// 정방형 격자 적층: 직경 d 원을 행/열로 단순 적층
long long packSquare(double dx, double dy, double d) {
    return static_cast<long long>(std::floor(dx / d)) * static_cast<long long>(std::floor(dy / d));
}

// 육각(staggered) 적층: 짝수 행을 d/2 오프셋, 행 간격 d*sqrt(3)/2
long long packHex(double dx, double dy, double d) {
    if (dx < d || dy < d) {
        return 0;
    }
    const double rowPitch = d * std::sqrt(3.0) / 2.0;
    const long long nRows = 1 + static_cast<long long>(std::floor((dy - d) / rowPitch));
    const long long nOdd = static_cast<long long>(std::floor(dx / d));         // 홀수 행 (시작 x = d/2)
    const long long nEven = static_cast<long long>(std::floor(dx / d - 0.5));  // 짝수 행 (시작 x = d)
    return (nRows + 1) / 2 * nOdd + nRows / 2 * nEven;
}

}  // namespace

// ponytail: 권선수는 long long 범위(약 9e18)까지만 유효. 그 이상이 필요하면 double 반환으로 변경.
int coilTurn(double dx, double dy, int awg, long long* nTurn, double* fillFactor) {
    if (!(dx > 0.0) || !(dy > 0.0) || !std::isfinite(dx) || !std::isfinite(dy)) {
        return 1;
    }
    if (awg < kAwgMin || awg > kAwgMax) {
        return 2;
    }

    // 베어 구리 직경: ASTM B258, d(mm) = 0.127 * 92^((36 - awg)/39)
    const double dBare = 0.127 * std::pow(92.0, (36 - awg) / 39.0);
    const double dIns = kHeavyBuildOdInch[awg - kAwgMin] * 25.4;

    // 정방형, 육각(행 방향 x축), 육각(행 방향 y축) 중 최다 권선수 채택
    const long long n = std::max({packSquare(dx, dy, dIns), packHex(dx, dy, dIns), packHex(dy, dx, dIns)});

    *nTurn = n;
    *fillFactor = n * (kPi / 4.0) * (dBare * dBare) / (dx * dy);  // MATLAB과 같은 연산 순서
    return 0;
}
