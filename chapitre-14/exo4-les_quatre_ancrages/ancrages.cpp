#include <iostream>
#include <string>
#include <cmath>

static int mod4(int k) {
    int r = k % 4;
    if (r < 0) r += 4;
    return r;
}

static void rotateQuarter(long long a, long long b, int k, long long& outX, long long& outZ) {
    switch (mod4(k)) {
        case 0: outX = a;  outZ = b;  break;
        case 1: outX = b;  outZ = -a; break;
        case 2: outX = -a; outZ = -b; break;
        case 3: outX = -b; outZ = a;  break;
    }
}

static std::string evalVue(long long hx, long long hz, int hk, long long px, long long pz) {
    long long fx = 0, fz = 0, rx = 0, rz = 0;
    switch (mod4(hk)) {
        case 0: fx = 0;  fz = -1; rx = 1;  rz = 0;  break;
        case 1: fx = -1; fz = 0;  rx = 0;  rz = -1; break;
        case 2: fx = 0;  fz = 1;  rx = -1; rz = 0;  break;
        case 3: fx = 1;  fz = 0;  rx = 0;  rz = 1;  break;
    }

    long long vx = px - hx;
    long long vz = pz - hz;

    long long F = vx * fx + vz * fz;
    long long G = vx * rx + vz * rz;

    if (F > 0 && std::llabs(G) <= F) {
        return "VU";
    }
    return "HORS";
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long mx, mz, bx, bz, tx, tz, ax, az;
    if (!(std::cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az)) return 0;

    int N = 0;
    std::cin >> N;

    long long vuMonde = 0, vuCorps = 0, vuMain = 0, vuTete = 0;

    for (int t = 1; t <= N; ++t) {
        long long hx, hz, px, pz;
        int hk, pk;
        std::cin >> hx >> hz >> hk >> px >> pz >> pk;

        int kH = mod4(hk);
        int kP = mod4(pk);

        long long worldX = mx, worldZ = mz;
        long long corpsX = hx + bx, corpsZ = hz + bz;

        long long rotAx = 0, rotAz = 0;
        rotateQuarter(ax, az, kP, rotAx, rotAz);
        long long mainX = px + rotAx, mainZ = pz + rotAz;

        long long rotTx = 0, rotTz = 0;
        rotateQuarter(tx, tz, kH, rotTx, rotTz);
        long long teteX = hx + rotTx, teteZ = hz + rotTz;

        std::string eMonde = evalVue(hx, hz, kH, worldX, worldZ);
        std::string eCorps = evalVue(hx, hz, kH, corpsX, corpsZ);
        std::string eMain  = evalVue(hx, hz, kH, mainX,  mainZ);
        std::string eTete  = evalVue(hx, hz, kH, teteX,  teteZ);

        if (eMonde == "VU") vuMonde++;
        if (eCorps == "VU") vuCorps++;
        if (eMain  == "VU") vuMain++;
        if (eTete  == "VU") vuTete++;

        std::cout << t << " MONDE " << worldX << " " << worldZ << " " << eMonde << "\n";
        std::cout << t << " CORPS " << corpsX << " " << corpsZ << " " << eCorps << "\n";
        std::cout << t << " MAIN " << mainX << " " << mainZ << " " << eMain << "\n";
        std::cout << t << " TETE " << teteX << " " << teteZ << " " << eTete << "\n";
    }

    std::cout << "VU MONDE " << vuMonde
              << " CORPS " << vuCorps
              << " MAIN " << vuMain
              << " TETE " << vuTete << "\n";

    return 0;
}