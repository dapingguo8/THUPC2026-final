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
using pii = pair<int, int>;

#define rdi read<int>
#define rdi64 read<i64>
#define mp make_pair
#define fi first
#define se second
#define pb push_back

const int N = 5e5 + 10;

int n;
pii p[N];
void solve() {
    n = rdi();
    for (int i = 1; i <= n; i++)
        p[i].fi = rdi(), p[i].se = rdi();

    static int idx[N];
    iota(idx + 1, idx + n + 1, 1);
    sort(idx + 1, idx + n + 1, [](int i, int j) { return p[i] < p[j]; });

    static int st1[N], st2[N];
    int tp1 = 0, tp2 = 0;
    vector<array<int, 3>> res;
    for (int i = 1; i <= n; i++) {
        int x = idx[i];
        while (tp1 && p[st1[tp1]].se > p[x].se) {
            if (tp1 > 1)
                res.pb({st1[tp1 - 1], st1[tp1], x});
            tp1--;
        }
        st1[++tp1] = x;
        while (tp2 && p[st2[tp2]].se < p[x].se) {
            if (tp2 > 1)
                res.pb({st2[tp2 - 1], st2[tp2], x});
            tp2--;
        }
        st2[++tp2] = x;
    }

    cout << res.size() << "\n";
    for (auto [a, b, c] : res)
        cout << a << " " << b << " " << c << "\n";
}

int main() {
#ifdef LOCAL
    freopen("1.in", "r", stdin);
    freopen("1.out", "w", stdout);
#endif
    int T = rdi();
    while (T--)
    solve();
    return 0;
}