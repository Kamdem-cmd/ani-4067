#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>

static int mod4(int k) {
    int r = k % 4;
    if (r < 0) r += 4;
    return r;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long M = 0;
    std::string mode;
    if (!(std::cin >> M >> mode)) return 0;

    long long ex = 0, ey = 0, ez = 0;
    std::cin >> ex >> ey >> ez;

    int C = 0;
    std::cin >> C;
    std::vector<std::string> couleurs(C);
    for (int i = 0; i < C; ++i) {
        std::cin >> couleurs[i];
    }

    int N = 0;
    std::cin >> N;

    std::map<long long, int> rangParId;
    int prochainRang = 0;

    long long dessines = 0;
    bool ecranUni = false;

    for (int i = 0; i < N; ++i) {
        long long id = 0, hx = 0, hy = 0, hz = 0;
        int k = 0;
        std::cin >> id >> hx >> hy >> hz >> k;

        if (mode == "FILTRE" && id == M) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        auto it = rangParId.find(id);
        int rang = 0;
        if (it == rangParId.end()) {
            rang = prochainRang++;
            rangParId[id] = rang;
        } else {
            rang = it->second;
        }

        const std::string& col = couleurs[rang % C];

        int kr = mod4(k);
        long long fx = 0, fz = 0, rx = 0, rz = 0;
        switch (kr) {
            case 0: fx = 0;  fz = -1; rx = 1;  rz = 0;  break;
            case 1: fx = -1; fz = 0;  rx = 0;  rz = -1; break;
            case 2: fx = 0;  fz = 1;  rx = -1; rz = 0;  break;
            case 3: fx = 1;  fz = 0;  rx = 0;  rz = 1;  break;
        }

        long long regX = hx + 100LL * fx;
        long long regY = hy;
        long long regZ = hz + 100LL * fz;

        std::cout << id << " COULEUR " << col << " REGARD " << regX << " " << regY << " " << regZ << "\n";
        dessines++;

        long long vx = ex - hx;
        long long vy = ey - hy;
        long long vz = ez - hz;

        long long G = vx * rx + vz * rz;
        long long F = vx * fx + vz * fz;

        if (std::llabs(G) < 90LL && std::llabs(vy) < 110LL && std::llabs(F) < 100LL) {
            ecranUni = true;
        }
    }

    long long cubes = 3LL * dessines;
    std::cout << "DESSINES " << dessines << " CUBES " << cubes << "\n";
    std::cout << (ecranUni ? "ECRAN UNI\n" : "ECRAN NORMAL\n");
    return 0;
}