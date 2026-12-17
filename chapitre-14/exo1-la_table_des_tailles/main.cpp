#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    double L = 0.0, C = 0.0;
    if (!(std::cin >> L >> C)) return 0;

    int N = 0;
    if (!(std::cin >> N)) return 0;

    if (N == 0) {
        std::cout << "LISIBLES 0 SUR 0\n";
        return 0;
    }

    const double PI = 3.14159265358979323846;
    double D = L / C;
    double A = 20.0 / D;
    double tanHalfA = std::tan((A * 0.5) * PI / 180.0);

    long long lisibles = 0;

    for (int i = 0; i < N; ++i) {
        double h = 0.0, d = 0.0;
        std::cin >> h >> d;

        double angleDeg = 2.0 * std::atan(h / (2.0 * d)) * 180.0 / PI;
        double p = angleDeg * D;

        std::string verdict;
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            verdict = "LISIBLE";
            lisibles++;
        }

        double pRounded = std::floor(p * 10.0 + 0.5) / 10.0;
        long long m = static_cast<long long>(std::ceil(2.0 * d * tanHalfA));

        std::cout << static_cast<long long>(h) << " "
                  << static_cast<long long>(d) << " "
                  << std::fixed << std::setprecision(1) << pRounded << " "
                  << verdict << " " << m << "\n";
    }

    std::cout << "LISIBLES " << lisibles << " SUR " << N << "\n";
    return 0;
}