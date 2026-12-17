#include <iostream>
#include <vector>

struct Objet {
    long long x, z, hx, hz;
};

void tourner(long long x, long long z, int k, long long& outX, long long& outZ) {
    k = ((k % 4) + 4) % 4;
    if (k == 0) { outX = x; outZ = z; }
    else if (k == 1) { outX = z; outZ = -x; }
    else if (k == 2) { outX = -x; outZ = -z; }
    else { outX = -z; outZ = x; }
}

bool estEliminee(long long minX, long long maxX, long long minZ, long long maxZ,
                 long long cx, long long cz, int k, long long F) {
    const long long corners[4][2] = {
        {minX, minZ},
        {maxX, minZ},
        {maxX, maxZ},
        {minX, maxZ}
    };

    bool allRight = true;
    bool allLeft = true;
    bool allFar = true;

    for (int c = 0; c < 4; ++c) {
        long long tx = corners[c][0] - cx;
        long long tz = corners[c][1] - cz;
        long long rx = 0, rz = 0;
        tourner(tx, tz, k, rx, rz);

        if (!(rx + rz > 0)) allRight = false;
        if (!(rz - rx > 0)) allLeft = false;
        if (!(rz < -F)) allFar = false;
    }

    return allRight || allLeft || allFar;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long F = 0;
    int V = 0;
    if (!(std::cin >> F >> V)) return 0;

    struct Vue {
        long long cx, cz;
        int k;
    };
    std::vector<Vue> vues(V);
    for (int j = 0; j < V; ++j) {
        std::cin >> vues[j].cx >> vues[j].cz >> vues[j].k;
    }

    int N = 0;
    std::cin >> N;
    std::vector<Objet> objets(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> objets[i].x >> objets[i].z >> objets[i].hx >> objets[i].hz;
    }

    if (V == 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    for (int j = 0; j < V; ++j) {
        int elimJuste = 0, elimOubli = 0;
        for (int i = 0; i < N; ++i) {
            const auto& o = objets[i];
            if (estEliminee(o.x - o.hx, o.x + o.hx, o.z - o.hz, o.z + o.hz,
                            vues[j].cx, vues[j].cz, vues[j].k, F)) {
                elimJuste++;
            }
            if (estEliminee(-o.hx, o.hx, -o.hz, o.hz,
                            vues[j].cx, vues[j].cz, vues[j].k, F)) {
                elimOubli++;
            }
        }
        int dessJuste = N - elimJuste;
        int dessOubli = N - elimOubli;

        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << elimJuste << " DESSINES " << dessJuste << "\n";
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << elimOubli << " DESSINES " << dessOubli << "\n";
    }

    return 0;
}