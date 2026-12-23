#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    double B = 0.0, D = 0.0, W = 0.0;
    if (!(std::cin >> B >> D >> W)) return 0;

    double t1 = 0.0, x1 = 0.0, t2 = 0.0, x2 = 0.0;
    std::cin >> t1 >> x1 >> t2 >> x2;

    int M = 0;
    std::cin >> M;

    double v = (x2 - x1) / (t2 - t1);

    long long dehorsSans = 0;
    long long dehorsAvec = 0;

    for (int i = 0; i < M; ++i) {
        double u = 0.0;
        std::cin >> u;

        double e = u - t2;

        double xSansRaw = x2 + v * e;
        long long xSans = std::llround(xSansRaw);
        std::string etatSans = (std::llabs(xSans) > static_cast<long long>(std::llround(W))) ? "DEHORS" : "DEDANS";
        if (etatSans == "DEHORS") dehorsSans++;

        std::cout << static_cast<long long>(u) << " SANS " << xSans << " " << etatSans << " AVEC ";

        if (e > D) {
            std::cout << "ABSENT\n";
        } else {
            double eBorne = std::min(e, B);
            long long xAvec = std::llround(x2 + v * eBorne);
            std::string etatAvec = (std::llabs(xAvec) > static_cast<long long>(std::llround(W))) ? "DEHORS" : "DEDANS";
            if (etatAvec == "DEHORS") dehorsAvec++;
            std::cout << xAvec << " " << etatAvec << "\n";
        }
    }

    std::cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << "\n";
    return 0;
}