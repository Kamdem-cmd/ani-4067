#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <utility>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long E = 0, M = 0, c = 0;
    if (!(std::cin >> E >> M >> c)) return 0;

    int N = 0;
    std::cin >> N;

    struct Groupe {
        std::string maillage;
        std::string materiau;
        long long count = 0;
    };

    std::vector<Groupe> groupes;
    std::map<std::pair<std::string, std::string>, int> indexMap;

    for (int i = 0; i < N; ++i) {
        std::string m, mat;
        std::cin >> m >> mat;
        auto key = std::make_pair(m, mat);
        auto it = indexMap.find(key);
        if (it == indexMap.end()) {
            indexMap[key] = static_cast<int>(groupes.size());
            groupes.push_back({m, mat, 1});
        } else {
            groupes[it->second].count++;
        }
    }

    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
        std::cout << "UN_PAR_UN 0 CPU 0\n";
        std::cout << "INSTANCIE 0 CPU 0\n";
        std::cout << "GAIN 0\n";
        return 0;
    }

    long long sommePaquets = 0;
    for (const auto& g : groupes) {
        long long paquets = (g.count + M - 1) / M;
        sommePaquets += paquets;
        std::cout << "GROUPE " << g.maillage << " " << g.materiau << " " << g.count << " ORDRES " << paquets << "\n";
    }

    long long o1 = E * static_cast<long long>(N);
    long long o2 = E * sommePaquets;
    long long x1 = o1 * c;
    long long x2 = o2 * c;
    long long gain = x1 - x2;

    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << "\n";
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << "\n";
    std::cout << "GAIN " << gain << "\n";

    return 0;
}