#include <iostream>
#include <string>
#include <cmath>

struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;
};

struct Quat {
    double x = 0.0, y = 0.0, z = 0.0, w = 1.0;
};

static Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

static Vec3 rotateQuat(const Quat& q, const Vec3& v) {
    Vec3 u{q.x, q.y, q.z};
    Vec3 c1 = cross(u, v);
    Vec3 c2 = cross(u, c1);
    return {
        v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
        v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
        v.z + 2.0 * q.w * c1.z + 2.0 * c2.z
    };
}

static long long toMilli(double v) {
    return static_cast<long long>(std::llround(v * 1000.0));
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::string mode;
    if (!(std::cin >> mode)) return 0;

    int N = 0;
    std::cin >> N;

    if (N == 0) {
        std::cout << "ERREURS 0 SUR 0\n";
        return 0;
    }

    const double PI = 3.14159265358979323846;
    const Vec3 avant0{0.0, 0.0, -1.0};
    const Vec3 haut0{0.0, 1.0, 0.0};

    long long erreurs = 0;

    for (int i = 1; i <= N; ++i) {
        double aDeg = 0.0, bDeg = 0.0;
        std::cin >> aDeg >> bDeg;

        double ha = (aDeg * PI / 180.0) * 0.5;
        double hb = (bDeg * PI / 180.0) * 0.5;

        Quat qSent{
            std::cos(ha) * std::sin(hb),
            std::sin(ha) * std::cos(hb),
            -std::sin(ha) * std::sin(hb),
            std::cos(ha) * std::cos(hb)
        };

        Quat qRecv;
        if (mode == "WXYZ") {
            // Flux reçu : [x, y, z, w] -> interprété comme [w, x, y, z]
            qRecv.w = qSent.x;
            qRecv.x = qSent.y;
            qRecv.y = qSent.z;
            qRecv.z = qSent.w;
        } else {
            qRecv = qSent;
        }

        Vec3 aSent = rotateQuat(qSent, avant0);
        Vec3 hSent = rotateQuat(qSent, haut0);

        Vec3 aRecv = rotateQuat(qRecv, avant0);
        Vec3 hRecv = rotateQuat(qRecv, haut0);

        long long sax = toMilli(aSent.x), say = toMilli(aSent.y), saz = toMilli(aSent.z);
        long long shx = toMilli(hSent.x), shy = toMilli(hSent.y), shz = toMilli(hSent.z);

        long long rax = toMilli(aRecv.x), ray = toMilli(aRecv.y), raz = toMilli(aRecv.z);
        long long rhx = toMilli(hRecv.x), rhy = toMilli(hRecv.y), rhz = toMilli(hRecv.z);

        bool avantOk = (sax == rax && say == ray && saz == raz);
        bool hautOk  = (shx == rhx && shy == rhy && shz == rhz);

        std::string verdict;
        if (avantOk && hautOk) {
            verdict = "JUSTE";
        } else {
            erreurs++;
            verdict = avantOk ? "RENVERSE" : "FAUX";
        }

        std::cout << i << " ENVOYE " << sax << " " << say << " " << saz << " "
                  << shx << " " << shy << " " << shz << "\n";
        std::cout << i << " RECU " << rax << " " << ray << " " << raz << " "
                  << rhx << " " << rhy << " " << rhz << " " << verdict << "\n";
    }

    std::cout << "ERREURS " << erreurs << " SUR " << N << "\n";
    return 0;
}