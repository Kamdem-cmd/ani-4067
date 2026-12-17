#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Poste {
    std::string nom;
    long long cout;
    int ordre;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long tout = 0;
    int N = 0;
    if (!(std::cin >> tout >> N)) return 0;

    std::vector<Poste> postes(N);
    long long sommeCouts = 0;

    for (int i = 0; i < N; ++i) {
        long long t = 0;
        std::cin >> postes[i].nom >> t;
        postes[i].cout = tout - t;
        postes[i].ordre = i;
        sommeCouts += postes[i].cout;
    }

    std::stable_sort(postes.begin(), postes.end(), [](const Poste& a, const Poste& b) {
        return a.cout > b.cout;
    });

    for (int i = 0; i < N; ++i) {
        std::cout << (i + 1) << " " << postes[i].nom << " " << postes[i].cout << "\n";
    }

    long long reste = tout - sommeCouts;
    std::cout << "TOTAL " << sommeCouts << "\n";
    std::cout << "RESTE " << reste << "\n";

    return 0;
}