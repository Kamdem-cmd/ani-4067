#include <iostream>
#include <string>
#include <vector>

struct Tache {
    std::string nom;
    long long cout;
    char P;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::vector<Tache> taches(N);
    long long mono = 0;
    long long sommeU = 0;
    long long sommeV = 0;
    std::vector<std::string> doublent;

    for (int i = 0; i < N; ++i) {
        std::cin >> taches[i].nom >> taches[i].cout >> taches[i].P;
        mono += taches[i].cout;
        if (taches[i].P == 'V') {
            sommeV += taches[i].cout;
            doublent.push_back(taches[i].nom);
        } else {
            sommeU += taches[i].cout;
        }
    }

    long long stereo = sommeU + 2LL * sommeV;
    long long naif = 2LL * mono;
    long long economie = naif - stereo;

    std::cout << "MONO " << mono << "\n";
    std::cout << "STEREO " << stereo << "\n";
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        long long rapport = (stereo * 100LL) / mono;
        std::cout << "RAPPORT " << rapport << "\n";
    }
    std::cout << "NAIF " << naif << "\n";
    std::cout << "ECONOMIE " << economie << "\n";
    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const auto& name : doublent) {
            std::cout << " " << name;
        }
    }
    std::cout << "\n";

    return 0;
}