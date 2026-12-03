#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::string mode;
    long long W = 0, H = 0;
    if (!(std::cin >> mode >> W >> H)) return 0;

    long long recW = W;
    long long recH = H;
    if (mode == "SIM") {
        recW = W / 2;
        recH = H;
    }

    std::cout << "RECOMMANDE " << recW << " " << recH << "\n";

    long long a = 0, b = 0, T = 0;
    std::cin >> a >> b >> T;

    int N = 0;
    std::cin >> N;

    long long meilleure = -1;

    for (int i = 0; i < N; ++i) {
        long long s = 0;
        std::cin >> s;

        if (s < 20) s = 20;
        if (s > 200) s = 200;

        long long w = (recW * s) / 100;
        long long h = (recH * s) / 100;
        if (w < 64) w = 64;
        if (h < 64) h = 64;

        long long p = w * h;
        long long gpu = a + (b * p) / 1000000LL;

        bool ok = (gpu <= T);
        if (ok && (meilleure == -1 || s > meilleure)) {
            meilleure = s;
        }

        std::cout << s << " " << w << " " << h << " " << p << " " << gpu << " " << (ok ? "OK" : "TROP") << "\n";
    }

    if (meilleure == -1) {
        std::cout << "MEILLEURE AUCUNE\n";
    } else {
        std::cout << "MEILLEURE " << meilleure << "\n";
    }

    return 0;
}