#include <bits/stdc++.h>
using namespace std;

template <typename T> T read() {
    T x = 0, f = 0;
    char ch = getchar();
    while (!isdigit(ch)) {
        f |= ch == '-';
        ch = getchar();
    }
    while (isdigit(ch))
        x = x * 10 + (ch - '0'), ch = getchar();
    return f ? -x : x;
}

using i64 = long long;
using vi = vector<int>;
using pii = pair<i64, i64>;

#define rdi read<int>
#define rdi64 read<i64>
#define mp make_pair
#define fi first
#define se second
#define pb push_back

const int N = 5e5 + 10;
int n;
pii p[N];

struct Tri {
    int a, b, c;
};
vector<Tri> all_tris, ans, cur;

__int128_t cross(pii a, pii b, pii c) {
    return (__int128_t)(b.fi - a.fi) * (c.se - a.se) -
           (__int128_t)(b.se - a.se) * (c.fi - a.fi);
}

int sgn(__int128_t x) { return x < 0 ? -1 : (x > 0 ? 1 : 0); }

bool in_tri(pii a, pii b, pii c, pii pt) {
    int c1 = sgn(cross(a, b, pt)), c2 = sgn(cross(b, c, pt)),
        c3 = sgn(cross(c, a, pt));
    return (c1 > 0 && c2 > 0 && c3 > 0) || (c1 < 0 && c2 < 0 && c3 < 0);
}

bool seg_cross(pii a, pii b, pii c, pii d) {
    if (max(a.fi, b.fi) < min(c.fi, d.fi) ||
        max(c.fi, d.fi) < min(a.fi, b.fi) ||
        max(a.se, b.se) < min(c.se, d.se) || max(c.se, d.se) < min(a.se, b.se))
        return 0;
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 &&
           sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}

bool tri_cross(Tri t1, Tri t2) {
    pii p1[] = {p[t1.a], p[t1.b], p[t1.c]}, p2[] = {p[t2.a], p[t2.b], p[t2.c]};

    for (int i = 0; i < 3; i++) {
        if (in_tri(p1[0], p1[1], p1[2], p2[i]))
            return 1;
        if (in_tri(p2[0], p2[1], p2[2], p1[i]))
            return 1;
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (seg_cross(p1[i], p1[(i + 1) % 3], p2[j], p2[(j + 1) % 3]))
                return 1;
        }
    }

    pii cent1 = {(p1[0].fi + p1[1].fi + p1[2].fi) / 3,
                 (p1[0].se + p1[1].se + p1[2].se) / 3};
    pii cent2 = {(p2[0].fi + p2[1].fi + p2[2].fi) / 3,
                 (p2[0].se + p2[1].se + p2[2].se) / 3};
    if (in_tri(p1[0], p1[1], p1[2], cent2))
        return 1;
    if (in_tri(p2[0], p2[1], p2[2], cent1))
        return 1;

    return 0;
}

void dfs(int u) {
    if (u == (int)all_tris.size()) {
        if (cur.size() > ans.size())
            ans = cur;
        return;
    }
    if (cur.size() + all_tris.size() - u <= ans.size())
        return;

    bool ok = 1;
    for (auto t : cur) {
        if (tri_cross(t, all_tris[u])) {
            ok = 0;
            break;
        }
    }

    if (ok) {
        cur.pb(all_tris[u]);
        dfs(u + 1);
        cur.pop_back();
    }
    dfs(u + 1);
}

void solve() {
    n = rdi();
    for (int i = 1; i <= n; i++) {
        p[i].fi = rdi64() * 3;
        p[i].se = rdi64() * 3;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            for (int k = j + 1; k <= n; k++) {
                vector<pair<pii, int>> v = {{p[i], i}, {p[j], j}, {p[k], k}};
                sort(v.begin(), v.end());
                if ((__int128_t)(v[0].fi.se - v[1].fi.se) *
                        (v[1].fi.se - v[2].fi.se) <
                    0) {
                    all_tris.pb({v[0].se, v[1].se, v[2].se});
                }
            }
        }
    }

    dfs(0);

    printf("%d\n", (int)ans.size());
    for (auto t : ans) {
        printf("%d %d %d\n", t.a, t.b, t.c);
    }
    
    all_tris.clear();
    ans.clear();
    cur.clear();
}

int main() {
#ifdef LOCAL
    freopen("1.in", "r", stdin);
    freopen("1.out", "w", stdout);
#endif
    int T = rdi();
    while(T --) solve();
    return 0;
}