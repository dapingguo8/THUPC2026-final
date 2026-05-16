#include "testlib.h"
#include <algorithm>
#include <vector>

using namespace std;

struct Point {
    long long x, y;
};

__int128_t cross(Point a, Point b, Point c) {
    return (__int128_t)(b.x - a.x) * (c.y - a.y) -
           (__int128_t)(b.y - a.y) * (c.x - a.x);
}

int sgn(__int128_t x) {
    if (x < 0)
        return -1;
    if (x > 0)
        return 1;
    return 0;
}

bool point_in_tri(Point p, Point a, Point b, Point c) {
    int c1 = sgn(cross(a, b, p));
    int c2 = sgn(cross(b, c, p));
    int c3 = sgn(cross(c, a, p));
    return (c1 == 1 && c2 == 1 && c3 == 1) ||
           (c1 == -1 && c2 == -1 && c3 == -1);
}

bool seg_cross(Point a, Point b, Point c, Point d) {
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 &&
           sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}

struct Triangle {
    int a, b, c;
    Point pa, pb, pc;
    long long min_x, max_x, min_y, max_y;
};

bool tri_intersect(const Triangle &t1, const Triangle &t2) {
    if (t1.max_x <= t2.min_x || t2.max_x <= t1.min_x)
        return false;
    if (t1.max_y <= t2.min_y || t2.max_y <= t1.min_y)
        return false;

    Point p1[] = {t1.pa, t1.pb, t1.pc};
    Point p2[] = {t2.pa, t2.pb, t2.pc};

    for (int i = 0; i < 3; i++) {
        if (point_in_tri(p1[i], p2[0], p2[1], p2[2]))
            return true;
        if (point_in_tri(p2[i], p1[0], p1[1], p1[2]))
            return true;
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (seg_cross(p1[i], p1[(i + 1) % 3], p2[j], p2[(j + 1) % 3]))
                return true;
        }
    }

    Point c1 = {t1.pa.x + t1.pb.x + t1.pc.x, t1.pa.y + t1.pb.y + t1.pc.y};
    Point p2_3[] = {{p2[0].x * 3, p2[0].y * 3},
                    {p2[1].x * 3, p2[1].y * 3},
                    {p2[2].x * 3, p2[2].y * 3}};
    if (point_in_tri(c1, p2_3[0], p2_3[1], p2_3[2]))
        return true;

    Point c2 = {t2.pa.x + t2.pb.x + t2.pc.x, t2.pa.y + t2.pb.y + t2.pc.y};
    Point p1_3[] = {{p1[0].x * 3, p1[0].y * 3},
                    {p1[1].x * 3, p1[1].y * 3},
                    {p1[2].x * 3, p1[2].y * 3}};
    if (point_in_tri(c2, p1_3[0], p1_3[1], p1_3[2]))
        return true;

    return false;
}

int main(int argc, char *argv[]) {
    registerTestlibCmd(argc, argv);

    int n = inf.readInt();
    vector<Point> pts(n + 1);
    for (int i = 1; i <= n; i++) {
        pts[i].x = inf.readInt();
        pts[i].y = inf.readInt();
    }

    int jans = ans.readInt();
    int pans = ouf.readInt(0, 2 * n, "m");

    vector<Triangle> tris(pans);
    for (int i = 0; i < pans; i++) {
        int a = ouf.readInt(1, n, "a");
        int b = ouf.readInt(1, n, "b");
        int c = ouf.readInt(1, n, "c");

        if (a == b || b == c || a == c)
            quitf(_wa, "Duplicate vertices");

        tris[i].a = a;
        tris[i].b = b;
        tris[i].c = c;
        tris[i].pa = pts[a];
        tris[i].pb = pts[b];
        tris[i].pc = pts[c];

        tris[i].min_x = min({pts[a].x, pts[b].x, pts[c].x});
        tris[i].max_x = max({pts[a].x, pts[b].x, pts[c].x});
        tris[i].min_y = min({pts[a].y, pts[b].y, pts[c].y});
        tris[i].max_y = max({pts[a].y, pts[b].y, pts[c].y});

        if (cross(tris[i].pa, tris[i].pb, tris[i].pc) == 0)
            quitf(_wa, "Collinear");

        vector<Point> v = {tris[i].pa, tris[i].pb, tris[i].pc};
        sort(v.begin(), v.end(),
             [](const Point &p1, const Point &p2) { return p1.x < p2.x; });

        __int128_t dy1 = v[0].y - v[1].y;
        __int128_t dy2 = v[1].y - v[2].y;
        if (dy1 * dy2 > 0)
            quitf(_wa, "Not harmonious");
    }

    sort(tris.begin(), tris.end(), [](const Triangle &t1, const Triangle &t2) {
        return t1.min_x < t2.min_x;
    });

    for (int i = 0; i < pans; i++) {
        for (int j = i + 1; j < pans; j++) {
            if (tris[j].min_x >= tris[i].max_x)
                break;
            if (tri_intersect(tris[i], tris[j]))
                quitf(_wa, "Intersect");
        }
    }

    if (pans < jans)
        quitf(_wa, "Suboptimal");
    if (pans > jans)
        quitf(_fail, "Better than jury");

    quitf(_ok, "OK");
    return 0;
}