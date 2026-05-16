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

const int N = 2e5 + 10, K = 4;
const i64 INFl = 1e18;

int n, a[N];
i64 sum[N];
i64 f[K + 1][K * 3][1 << (K * 2)][2];

void solve() {
    n = rdi();
    for (int i = 3; i <= n; i++)
        a[i] = rdi(), sum[i] = sum[i - 1] + a[i];

    for (int i = n; i >= 2; i--) {
        int o = i % (K + 1);

        static i64 psum[1 << (K * 2)];
        for (int s = 1; s < (1 << min(i - 1, 8)); s++) {
            int lb = __builtin_ctz(s);
            psum[s] = psum[s ^ (1 << lb)] + a[i - lb - 1];
        }

        auto move = [&](int j, int s, int p, int t) {
            // p=0 means leader first
            if (!p) {
                if (i + t > n)
                    return -INFl;
                if (j + t > 9) {
                    if (t == 0)
                        return -INFl;
                    return sum[n] - sum[i + t - 1] -
                           (sum[i + t - 1] - sum[i - j] - a[i] - psum[s]);
                } else {
                    if (t == 0)
                        return -f[i % (K + 1)][j][s][p ^ 1];
                    return a[i + t] - f[(i + t) % (K + 1)][j + t]
                                       [(s << t) | (1 << (t - 1))][p ^ 1];
                }
            } else {
                if (i - j + t > n || t == j)
                    return -INFl;
                if (t < j) {
                    if (s >> (j - t - 1) & 1)
                        return -INFl;
                    if (t == 0)
                        return -f[i % (K + 1)][j][s][p ^ 1];
                    return a[i - j + t] -
                           f[i % (K + 1)][j - t][s & ((1 << (j - t - 1)) - 1)]
                            [p ^ 1];
                } else {
                    return a[i - j + t] - f[(i - j + t) % (K + 1)][t - j][0][p];
                }
            }
        };

        for (int j = 1; j <= min(i - 1, 9); j++) {
            for (int s = 0; s < (1 << (j - 1)); s++) {
                i64 v0 = -INFl, v1 = -INFl;
                for (int t = 1; t <= min(4, n - i); t++)
                    v0 = max(v0, move(j, s, 0, t));
                for (int t = 1; t <= min(4, n - i + j); t++)
                    v1 = max(v1, move(j, s, 1, t));
                if (v0 != -INFl)
                    f[o][j][s][0] = v0;
                if (v1 != -INFl)
                    f[o][j][s][1] = v1;
                if (v0 == -INFl && v1 == -INFl) {
                    f[o][j][s][0] = f[o][j][s][1] = 0;
                    continue;
                } else {
                    if (v0 == -INFl)
                        f[o][j][s][0] = move(j, s, 0, 0);
                    if (v1 == -INFl)
                        f[o][j][s][1] = move(j, s, 1, 0);
                }
            }
        }
    }
    cout << f[2][1][0][1] << '\n';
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