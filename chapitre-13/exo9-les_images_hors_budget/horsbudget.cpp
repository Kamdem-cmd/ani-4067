#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

long long floorDiv(long long a, long long b) {
    long long q = a / b;
    long long r = a % b;
    if (r != 0 && ((r < 0) != (b < 0))) {
        --q;
    }
    return q;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long B = 0, L = 0;
    int N = 0;
    if (!(std::cin >> B >> L >> N)) return 0;

    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    std::vector<long long> temps(N);
    long long somme = 0;
    long long maxVal = 0;
    long long minVal = 0;
    long long horsBudget = 0;

    for (int i = 0; i < N; ++i) {
        std::cin >> temps[i];
        somme += temps[i];
        if (i == 0 || temps[i] > maxVal) maxVal = temps[i];
        if (i == 0 || temps[i] < minVal) minVal = temps[i];
        if (temps[i] > B) horsBudget++;
    }

    long long moyenne = somme / N;

    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());
    long long mediane = tries[(N - 1) / 2];

    long long pourMille = (horsBudget * 1000LL) / N;

    std::cout << "MOYENNE " << moyenne << "\n";
    std::cout << "MEDIANE " << mediane << "\n";
    std::cout << "MAX " << maxVal << "\n";
    std::cout << "HORS_BUDGET " << horsBudget << "\n";
    std::cout << "POUR_MILLE " << pourMille << "\n";

    long long debutHist = floorDiv(minVal, L) * L;
    long long finHist = floorDiv(maxVal, L) * L;

    for (long long a = debutHist; a <= finHist; a += L) {
        long long count = 0;
        for (long long t : temps) {
            if (t >= a && t < a + L) {
                count++;
            }
        }
        std::cout << "HISTO " << a << " " << count << "\n";
    }

    long long bestLen = 0;
    int bestStart = -1;
    long long curLen = 0;
    int curStart = -1;

    for (int i = 0; i < N; ++i) {
        if (temps[i] > B) {
            if (curLen == 0) {
                curStart = i + 1;
            }
            curLen++;
            if (curLen > bestLen) {
                bestLen = curLen;
                bestStart = curStart;
            }
        } else {
            curLen = 0;
            curStart = -1;
        }
    }

    if (bestLen == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << bestLen << " DEBUT " << bestStart << "\n";
    }

    return 0;
}