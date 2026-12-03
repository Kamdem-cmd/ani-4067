#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long v = 0, dt = 0, T = 0;
    if (!(std::cin >> v >> dt >> T)) return 0;

    int N = 0;
    std::cin >> N;

    long long attendue = T * v * dt;
    std::cout << "ATTENDUE " << attendue << "\n";

    long long fausses = 0;
    for (int i = 1; i <= N; ++i) {
        long long E = 1, K = 1;
        std::string D;
        std::cin >> E >> D >> K;

        long long u = (D == "DEHORS") ? 1LL : E;
        long long position = (T * u * v * dt) / K;

        std::string verdict;
        if (u == K) {
            verdict = "JUSTE";
        } else if (u > K) {
            verdict = "TROP_VITE";
            fausses++;
        } else {
            verdict = "TROP_LENT";
            fausses++;
        }

        std::cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << "\n";
    }

    std::cout << "FAUSSES " << fausses << "\n";

    return 0;
}