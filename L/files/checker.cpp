#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAX_SUM_N = 200000 + 5;
const int INF = 1000000000;
int n, currentCase;
struct Point { int x, y; } p[MAX_SUM_N];
struct Triangle { int v[3]; };

namespace {

inline bool pointLessById(int a, int b) {
    return p[a].x != p[b].x ? p[a].x < p[b].x : p[a].y < p[b].y;
}
inline void sort3(int& a, int& b, int& c) {
    if (pointLessById(b, a)) swap(a, b);
    if (pointLessById(c, b)) swap(b, c);
    if (pointLessById(b, a)) swap(a, b);
}
inline ll cross(int a, int b, int c) {
    return 1LL * (p[b].x - p[a].x) * (p[c].y - p[a].y) - 1LL * (p[b].y - p[a].y) * (p[c].x - p[a].x);
}
inline int sgnll(ll x) { return (x > 0) - (x < 0); }
inline int cmpFrac(ll an, int ad, ll bn, int bd) {
    __int128 lhs = (__int128)an * bd;
    __int128 rhs = (__int128)bn * ad;
    return (lhs > rhs) - (lhs < rhs);
}
struct Segment { int a, b, dx, dy, tri_id, pos; };
inline Segment makeSegment(int a, int b, int tri_id, int pos) {
    if (p[b].x < p[a].x) swap(a, b);
    return {a, b, p[b].x - p[a].x, p[b].y - p[a].y, tri_id, pos};
}
inline ll yNumAt(const Segment& s, int x) {
    return 1LL * p[s.a].y * s.dx + 1LL * s.dy * (x - p[s.a].x);
}
inline int cmpSegAt(const Segment& s1, const Segment& s2, int x, int side) {
    int c = cmpFrac(yNumAt(s1, x), s1.dx, yNumAt(s2, x), s2.dx);
    if (c) return c;
    c = cmpFrac(s1.dy, s1.dx, s2.dy, s2.dx);
    return side > 0 ? c : -c;
}
inline bool properIntersect(const Segment& s1, const Segment& s2) {
    if (s1.tri_id == s2.tri_id) return false;
    int o1 = sgnll(cross(s1.a, s1.b, s2.a));
    int o2 = sgnll(cross(s1.a, s1.b, s2.b));
    int o3 = sgnll(cross(s2.a, s2.b, s1.a));
    int o4 = sgnll(cross(s2.a, s2.b, s1.b));
    return (o1 * o2 < 0) && (o3 * o4 < 0);
}
struct SortedTriangle { int v[3]; };
struct SweepEvent { int x, seg_id, type; };
struct SegLess {
    const vector<Segment>* segs;
    const int* curX;
    const int* curSide;
    bool operator()(int i, int j) const {
        if (i == j) return false;
        int c = cmpSegAt((*segs)[i], (*segs)[j], *curX, *curSide);
        if (c) return c < 0;
        int cp = (*segs)[i].pos - (*segs)[j].pos;
        return cp ? (cp < 0) : (i < j);
    }
};

inline int min3(int a, int b, int c) { return min(a, min(b, c)); }
inline int max3(int a, int b, int c) { return max(a, max(b, c)); }

}  // namespace

bool pairwiseDisjointOpenTriangles(const vector<Triangle>& input, InStream& stream) {
    const int m = (int)input.size();
    if (m <= 1) return true;
    vector<SortedTriangle> tris(m);
    for (int i = 0; i < m; ++i) {
        int a = input[i].v[0], b = input[i].v[1], c = input[i].v[2];
        sort3(a, b, c);
        tris[i].v[0] = a, tris[i].v[1] = b, tris[i].v[2] = c;
    }
    vector<Segment> segs;
    segs.reserve(3 * m);
    for (int i = 0; i < m; ++i) {
        const auto& q = tris[i].v;
        bool ccw = (cross(q[0], q[1], q[2]) > 0);
        Segment s1 = makeSegment(q[0], q[1], i, ccw);
        Segment s2 = makeSegment(q[1], q[2], i, ccw);
        Segment s3 = makeSegment(q[0], q[2], i, !ccw);
        segs.push_back(s1), segs.push_back(s2), segs.push_back(s3);
    }
    vector<SweepEvent> ev;
    ev.reserve(2 * (int)segs.size());
    for (int i = 0, s = (int)segs.size(); i < s; ++i) {
        ev.push_back({p[segs[i].a].x, i, 1});
        ev.push_back({p[segs[i].b].x, i, -1});
    }
    sort(ev.begin(), ev.end(), [](const SweepEvent& A, const SweepEvent& B) {
        if (A.x != B.x) return A.x < B.x;
        return A.type < B.type;
    });
    int curX = 0, curSide = 1;
    SegLess segCmp{&segs, &curX, &curSide};
    using SegSet = set<int, SegLess>;
    SegSet status(segCmp);
    vector<SegSet::iterator> whereSeg(segs.size());
    vector<unsigned char> activeSeg(segs.size(), 0);
    vector<int> addBuf;
    addBuf.reserve(64);

    for (int i = 0, en = (int)ev.size(); i < en;) {
        int j = i;
        const int x = ev[i].x;
        while (j < en && ev[j].x == x) ++j;

        curX = x;
        curSide = -1;
        int k = i;
        while (k < j && ev[k].type == -1) {
            const int sid = ev[k].seg_id;
            if (activeSeg[sid]) {
                auto it = whereSeg[sid];
                auto pit = (it == status.begin()) ? status.end() : prev(it);
                auto nit = next(it);
                status.erase(it);
                activeSeg[sid] = 0;
                if (pit != status.end() && nit != status.end() && properIntersect(segs[*pit], segs[*nit])) {
                    const Segment& A = segs[*pit];
                    const Segment& B = segs[*nit];
                    stream.quitf(_wa,
                                 "case %d: intersecting triangles: proper edge intersection between (%d,%d)-(%d,%d) and (%d,%d)-(%d,%d)",
                                 currentCase,
                                 p[A.a].x, p[A.a].y, p[A.b].x, p[A.b].y,
                                 p[B.a].x, p[B.a].y, p[B.b].x, p[B.b].y);
                    return false;
                }
            }
            ++k;
        }

        curSide = +1;
        addBuf.clear();
        addBuf.reserve(j - k);
        while (k < j) addBuf.push_back(ev[k++].seg_id);
        sort(addBuf.begin(), addBuf.end(), [&](int a, int b) {
            return segCmp(a, b);
        });
        for (int idx = 0, sz = (int)addBuf.size(); idx < sz; ++idx) {
            const int sid = addBuf[idx];
            auto it = status.insert(sid).first;
            whereSeg[sid] = it;
            activeSeg[sid] = 1;
            auto pit = (it == status.begin()) ? status.end() : prev(it);
            auto nit = next(it);
            if (pit != status.end() && properIntersect(segs[*pit], segs[sid])) {
                const Segment& A = segs[*pit];
                const Segment& B = segs[sid];
                stream.quitf(_wa,
                             "case %d: intersecting triangles: proper edge intersection between (%d,%d)-(%d,%d) and (%d,%d)-(%d,%d)",
                             currentCase,
                             p[A.a].x, p[A.a].y, p[A.b].x, p[A.b].y,
                             p[B.a].x, p[B.a].y, p[B.b].x, p[B.b].y);
                return false;
            }
            if (nit != status.end() && properIntersect(segs[sid], segs[*nit])) {
                const Segment& A = segs[sid];
                const Segment& B = segs[*nit];
                stream.quitf(_wa,
                             "case %d: intersecting triangles: proper edge intersection between (%d,%d)-(%d,%d) and (%d,%d)-(%d,%d)",
                             currentCase,
                             p[A.a].x, p[A.a].y, p[A.b].x, p[A.b].y,
                             p[B.a].x, p[B.a].y, p[B.b].x, p[B.b].y);
                return false;
            }
            if (pit != status.end() && nit != status.end() && segs[*pit].tri_id == segs[*nit].tri_id) {
                const SortedTriangle& Ta = tris[segs[*pit].tri_id], Tb = tris[segs[sid].tri_id];
                stream.quitf(_wa,
                             "case %d: intersecting triangles ((%d,%d), (%d,%d), (%d,%d)) and ((%d,%d), (%d,%d), (%d,%d))",
                             currentCase,
                             p[Ta.v[0]].x, p[Ta.v[0]].y, p[Ta.v[1]].x, p[Ta.v[1]].y, p[Ta.v[2]].x, p[Ta.v[2]].y,
                             p[Tb.v[0]].x, p[Tb.v[0]].y, p[Tb.v[1]].x, p[Tb.v[1]].y, p[Tb.v[2]].x, p[Tb.v[2]].y);
                return false;
            }
        }
        i = j;
    }

    return true;
}

int readAns(InStream& stream) {
    int m = stream.readInt(0, n << 1, "m");
    vector<Triangle> tris(m);
    for (int i = 0; i < m; ++i) {
        int a = stream.readInt(1, n, "ai");
        int b = stream.readInt(1, n, "bi");
        int c = stream.readInt(1, n, "ci");
        if (a == b || b == c || c == a) {
            stream.quitf(_wa, "case %d: output does not form a triangle, vertices are %d %d %d", currentCase, a, b, c);
        }
        ll midx = 1LL * p[a].x + p[b].x + p[c].x - min3(p[a].x, p[b].x, p[c].x) - max3(p[a].x, p[b].x, p[c].x);
        ll midy = 1LL * p[a].y + p[b].y + p[c].y - min3(p[a].y, p[b].y, p[c].y) - max3(p[a].y, p[b].y, p[c].y);
        if ((p[a].x == midx && p[a].y == midy) ||
            (p[b].x == midx && p[b].y == midy) ||
            (p[c].x == midx && p[c].y == midy)) {
            stream.quitf(_wa, "case %d: triangle is not well-shaped, vertices are %d %d %d", currentCase, a, b, c);
        }
        tris[i].v[0] = a, tris[i].v[1] = b, tris[i].v[2] = c;
    }
    if (!pairwiseDisjointOpenTriangles(tris, stream)) return -1;
    return m;
}

int main(int argc, char** argv) {
    registerTestlibCmd(argc, argv);

    const int T = inf.readInt();
    int sumN = 0;
    for (currentCase = 1; currentCase <= T; ++currentCase) {
        setTestCase(currentCase);
        n = inf.readInt();
        for (int i = 1; i <= n; ++i) {
            p[i].x = inf.readInt();
            p[i].y = inf.readInt();
        }

        const int jans = readAns(ans);
        const int pans = readAns(ouf);
        if (jans > pans) {
            quitf(_wa, "case %d: jury has the better answer: jans=%d, pans=%d", currentCase, jans, pans);
        } else if (jans < pans) {
            quitf(_fail, "case %d: participant has the better answer: jans=%d, pans=%d", currentCase, jans, pans);
        }
    }
    quitf(_ok, "all %d cases passed", T);
    return 0;
}