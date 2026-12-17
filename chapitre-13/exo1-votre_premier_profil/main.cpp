#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

long long calculerMediane(std::vector<long long> col) {
    std::sort(col.begin(), col.end());
    return col[(col.size() - 1) / 2];
}

long long calculerMax(const std::vector<long long>& col) {
    long long m = col[0];
    for (long long v : col) {
        if (v > m) m = v;
    }
    return m;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    if (N == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    std::vector<long long> g(N), c(N), o(N), e(N), l(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> g[i] >> c[i] >> o[i] >> e[i] >> l[i];
    }

    const std::string noms[5] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    const std::vector<long long>* cols[5] = {&g, &c, &o, &e, &l};

    long long medG = calculerMediane(g);
    long long medC = calculerMediane(c);

    for (int k = 0; k < 5; ++k) {
        long long med = calculerMediane(*cols[k]);
        long long mx = calculerMax(*cols[k]);
        std::cout << noms[k] << " MEDIANE " << med << " MAX " << mx << "\n";
    }

    if (medG > medC) {
        std::cout << "LIMITE CARTE\n";
    } else if (medC > medG) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }

    return 0;
}