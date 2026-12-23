#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <algorithm>

struct Pose {
    double t;
    double x;
    double l;
};

static double wrap360(double deg) {
    double r = std::fmod(deg, 360.0);
    if (r < 0.0) r += 360.0;
    return r;
}

static double round1(double v) {
    return std::llround(v * 10.0) / 10.0;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N) || N <= 0) return 0;

    std::vector<Pose> poses(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> poses[i].t >> poses[i].x >> poses[i].l;
    }

    int M = 0;
    std::cin >> M;

    std::vector<double> instants(M);
    for (int i = 0; i < M; ++i) {
        std::cin >> instants[i];
    }

    double maxSautBrut = 0.0;
    double maxSautLisse = 0.0;
    bool hasPrev = false;
    double prevBrutX = 0.0;
    double prevLisseX = 0.0;

    for (int i = 0; i < M; ++i) {
        double u = instants[i];

        // BRUT : plus grand t <= u, sinon première
        int brutIdx = 0;
        for (int j = 0; j < N; ++j) {
            if (poses[j].t <= u) brutIdx = j;
            else break;
        }
        double xb = poses[brutIdx].x;
        double lb = poses[brutIdx].l;

        // LISSE
        double xl = 0.0, ll = 0.0;
        if (u <= poses.front().t) {
            xl = poses.front().x;
            ll = poses.front().l;
        } else if (u >= poses.back().t) {
            xl = poses.back().x;
            ll = poses.back().l;
        } else {
            int idxA = 0;
            for (int j = 0; j + 1 < N; ++j) {
                if (poses[j].t <= u && u < poses[j + 1].t) {
                    idxA = j;
                    break;
                }
            }
            const Pose& A = poses[idxA];
            const Pose& B = poses[idxA + 1];
            double f = (u - A.t) / (B.t - A.t);
            xl = A.x + f * (B.x - A.x);

            double diff = B.l - A.l + 540.0;
            double modDiff = std::fmod(diff, 360.0);
            if (modDiff < 0.0) modDiff += 360.0;
            double e = modDiff - 180.0;
            ll = wrap360(A.l + f * e);
        }

        if (hasPrev) {
            maxSautBrut = std::max(maxSautBrut, std::abs(xb - prevBrutX));
            maxSautLisse = std::max(maxSautLisse, std::abs(xl - prevLisseX));
        }
        prevBrutX = xb;
        prevLisseX = xl;
        hasPrev = true;

        std::cout << static_cast<long long>(u) << " BRUT "
                  << static_cast<long long>(xb) << " "
                  << static_cast<long long>(lb) << " LISSE "
                  << std::fixed << std::setprecision(1)
                  << round1(xl) << " " << round1(ll) << "\n";
    }

    std::cout << "SAUT_MAX BRUT " << std::fixed << std::setprecision(1) << round1(maxSautBrut)
              << " LISSE " << round1(maxSautLisse) << "\n";
    return 0;
}