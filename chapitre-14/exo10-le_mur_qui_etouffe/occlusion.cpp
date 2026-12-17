#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

struct Vec2 {
    double x, z;
};

struct Segment {
    Vec2 a, b;
};

static double cross(const Vec2& o, const Vec2& a, const Vec2& b) {
    return (a.x - o.x) * (b.z - o.z) - (a.z - o.z) * (b.x - o.x);
}

static bool onSegment(const Vec2& p, const Vec2& a, const Vec2& b) {
    const double eps = 1e-9;
    return p.x >= std::min(a.x, b.x) - eps && p.x <= std::max(a.x, b.x) + eps &&
           p.z >= std::min(a.z, b.z) - eps && p.z <= std::max(a.z, b.z) + eps;
}

static bool segmentsIntersect(const Segment& s1, const Segment& s2) {
    const double eps = 1e-9;
    double d1 = cross(s2.a, s2.b, s1.a);
    double d2 = cross(s2.a, s2.b, s1.b);
    double d3 = cross(s1.a, s1.b, s2.a);
    double d4 = cross(s1.a, s1.b, s2.b);

    if (((d1 > eps && d2 < -eps) || (d1 < -eps && d2 > eps)) &&
        ((d3 > eps && d4 < -eps) || (d3 < -eps && d4 > eps))) {
        return true;
    }

    if (std::abs(d1) <= eps && onSegment(s1.a, s2.a, s2.b)) return true;
    if (std::abs(d2) <= eps && onSegment(s1.b, s2.a, s2.b)) return true;
    if (std::abs(d3) <= eps && onSegment(s2.a, s1.a, s1.b)) return true;
    if (std::abs(d4) <= eps && onSegment(s2.b, s1.a, s1.b)) return true;

    return false;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    double e = 0.0, sx = 0.0, sz = 0.0;
    if (!(std::cin >> e >> sx >> sz)) return 0;

    int W = 0;
    std::cin >> W;
    std::vector<Segment> murs(W);
    for (int i = 0; i < W; ++i) {
        std::cin >> murs[i].a.x >> murs[i].a.z >> murs[i].b.x >> murs[i].b.z;
    }

    int N = 0;
    std::cin >> N;

    long long prevV1 = 0, prevV3 = 0;
    long long s1Max = 0, s3Max = 0;

    for (int i = 1; i <= N; ++i) {
        Vec2 aud{0.0, 0.0};
        std::cin >> aud.x >> aud.z;

        Segment r1{aud, {sx, sz}};
        Segment r2{aud, {sx + e, sz}};
        Segment r3{aud, {sx, sz + e}};

        int b1 = 0;
        for (const auto& m : murs) {
            if (segmentsIntersect(r1, m)) {
                b1 = 1;
                break;
            }
        }

        int b2 = 0, b3 = 0;
        for (const auto& m : murs) {
            if (segmentsIntersect(r2, m)) {
                b2 = 1;
                break;
            }
        }
        for (const auto& m : murs) {
            if (segmentsIntersect(r3, m)) {
                b3 = 1;
                break;
            }
        }

        int totalBloques = b1 + b2 + b3;

        long long v1 = 1000LL - 700LL * b1;
        long long c1 = 1000LL - 900LL * b1;

        long long v3 = static_cast<long long>(std::floor(1000.0 - (700.0 * totalBloques) / 3.0 + 0.5));
        long long c3 = 1000LL - 300LL * totalBloques;

        std::cout << i << " UN " << b1 << " " << v1 << " " << c1
                  << " TROIS " << totalBloques << " " << v3 << " " << c3 << "\n";

        if (i > 1) {
            s1Max = std::max(s1Max, std::llabs(v1 - prevV1));
            s3Max = std::max(s3Max, std::llabs(v3 - prevV3));
        }
        prevV1 = v1;
        prevV3 = v3;
    }

    std::cout << "SAUT_MAX UN " << s1Max << " TROIS " << s3Max << "\n";
    return 0;
}