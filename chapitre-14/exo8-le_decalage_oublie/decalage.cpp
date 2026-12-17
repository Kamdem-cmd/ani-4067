#include <iostream>
#include <string>
#include <vector>

struct Config {
    std::string nom;
    long long w, h, y, f;
    long long debit;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    if (N == 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<Config> configs(N);
    int plusGourmandIdx = 0;

    for (int i = 0; i < N; ++i) {
        std::cin >> configs[i].nom >> configs[i].w >> configs[i].h >> configs[i].y >> configs[i].f;
        configs[i].debit = configs[i].w * configs[i].h * configs[i].y * configs[i].f;
        if (configs[i].debit > configs[plusGourmandIdx].debit) {
            plusGourmandIdx = i;
        }
        std::cout << configs[i].nom << " DEBIT " << configs[i].debit << "\n";
    }

    long long debitBase = configs[0].debit;
    for (int i = 0; i < N; ++i) {
        long long rapport = (configs[i].debit * 100LL) / debitBase;
        std::cout << "RAPPORT " << configs[i].nom << " " << rapport << "\n";
    }

    std::cout << "PLUS_GOURMAND " << configs[plusGourmandIdx].nom << "\n";

    return 0;
}