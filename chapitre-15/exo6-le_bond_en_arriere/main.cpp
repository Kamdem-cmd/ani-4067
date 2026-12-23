#include <iostream>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    if (N == 0) {
        std::cout << "BONDS SANS 0 AVEC 0\n";
        std::cout << "RECUL_MAX SANS 0 AVEC 0\n";
        std::cout << "DESORDRE 0 SUR 0\n";
        std::cout << "JETES 0\n";
        return 0;
    }

    bool hasMaxSeq = false;
    long long maxSeq = 0;

    bool hasSansPrev = false;
    long long sansPrevSeq = 0, sansPrevX = 0;
    long long sansBonds = 0, sansReculMax = 0;

    bool hasAvecPrev = false;
    long long avecPrevSeq = 0, avecPrevX = 0;
    long long avecBonds = 0, avecReculMax = 0;

    long long desordre = 0;
    long long jetes = 0;

    for (int i = 1; i <= N; ++i) {
        long long n = 0, x = 0;
        std::cin >> n >> x;

        if (hasMaxSeq && n < maxSeq) {
            desordre++;
        }
        if (!hasMaxSeq || n > maxSeq) {
            maxSeq = n;
            hasMaxSeq = true;
        }

        // Récepteur SANS
        if (hasSansPrev) {
            if (n < sansPrevSeq) sansBonds++;
            long long recul = sansPrevX - x;
            if (recul > sansReculMax) sansReculMax = recul;
        }
        sansPrevSeq = n;
        sansPrevX = x;
        hasSansPrev = true;

        // Récepteur AVEC
        bool applique = false;
        if (!hasAvecPrev) {
            applique = true;
        } else if (n >= avecPrevSeq) {
            applique = true;
        }

        if (applique) {
            if (hasAvecPrev) {
                if (n < avecPrevSeq) avecBonds++;
                long long recul = avecPrevX - x;
                if (recul > avecReculMax) avecReculMax = recul;
            }
            avecPrevSeq = n;
            avecPrevX = x;
            hasAvecPrev = true;
            std::cout << i << " " << n << " SANS " << x << " AVEC " << x << "\n";
        } else {
            jetes++;
            std::cout << i << " " << n << " SANS " << x << " AVEC JETE\n";
        }
    }

    std::cout << "BONDS SANS " << sansBonds << " AVEC " << avecBonds << "\n";
    std::cout << "RECUL_MAX SANS " << sansReculMax << " AVEC " << avecReculMax << "\n";
    std::cout << "DESORDRE " << desordre << " SUR " << N << "\n";
    std::cout << "JETES " << jetes << "\n";
    return 0;
}