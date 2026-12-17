#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

long long mediane(std::vector<long long> v) {
    std::sort(v.begin(), v.end());
    return v[(v.size() - 1) / 2];
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long B = 0;
    int R = 0;
    if (!(std::cin >> B >> R)) return 0;

    if (R == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int r = 0; r < R; ++r) {
        std::string nom;
        int n = 0;
        std::cin >> nom >> n;

        std::vector<long long> gs(n), cs(n), is(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> gs[i] >> cs[i] >> is[i];
        }

        long long medG = mediane(gs);
        long long medC = mediane(cs);
        long long medI = mediane(is);

        long long cadence = 1000000LL / medI;

        bool grandG = (2LL * medG > B);
        bool grandC = (2LL * medC > B);

        std::string verdict;
        if (grandG && grandC) {
            verdict = "LES_DEUX";
        } else if (grandG) {
            verdict = "CARTE";
        } else if (grandC) {
            verdict = "PROCESSEUR";
        } else {
            if (medI > B) {
                verdict = "ATTENTE";
            } else {
                verdict = "DANS_LE_BUDGET";
            }
        }

        std::cout << nom << " GPU " << medG
                  << " CPU " << medC
                  << " INTERVALLE " << medI
                  << " CADENCE " << cadence
                  << " " << verdict << "\n";
    }

    return 0;
}