#ifdef LOCAL
    #include <bits/include_all.h>
#else
    #include <bits/stdc++.h>
    #include <ext/pb_ds/assoc_container.hpp>
    #include <ext/pb_ds/tree_policy.hpp>
#endif

#pragma GCC target ("avx2")
#pragma GCC optimize ("Ofast")
#pragma GCC optimize ("unroll-loops")

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define int long long

using namespace std;
using namespace __gnu_pbds;

template <typename T> using oset = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <typename T> inline bool umin(T &a, const T &b) { if(a > b) { a = b; return 1; } return 0; }
template <typename T> inline bool umax(T &a, const T &b) { if(a < b) { a = b; return 1; } return 0; }

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;

const ll mod = 998244353;
const ll inf = 1e18;
const int MAX = 1000 + 42;

random_device rd;
mt19937 gen(rd());
uniform_int_distribution<ll> dis(1, inf);

const int B = 10;
int dp[MAX][2 * B + 1][1 << B];

void solve() {
    int n;
    cin >> n;
    vector<int> a(n - 2);
    for(auto &i : a) {
        cin >> i;
    }
    a.insert(a.begin(), 0);
    a.insert(a.begin(), 0);
    for(int i = 0; i < n; i++) {
        for(int d = 0; d < 2 * B + 1; d++) {
            for(int mask = 0; mask < (1 << B); mask++) {
                dp[i][d][mask] = -inf;
            }
        }
    }

    auto suff = a; for(int i = n - 2; ~i; i--) suff[i] += suff[i + 1]; suff.push_back(0);

    function<int(int, int, int)> rec = [&](int i, int d, int mask) {
        if(dp[i][d + B][mask] != -inf) return dp[i][d + B][mask];
//        cout << "AT: " << i << " " << i + d << " " << mask << endl;

        int ans = -inf;
        int x = i, y = i + d;
        // x - me, y - opponent, mask - visited in [i, j]

        auto have_visited = [&](int j) {
            if(j >= n) return true;
            if(j > max(x, y)) return false;
            return (mask >> j - min(x, y) & 1? true : false);
        };

        for(int delta = 1; delta <= 4; delta++) {
            if(have_visited(x + delta)) continue;

            int new_x = x + delta;
            if(max(new_x, y) - min(new_x, y) >= B) continue;

            int new_mask = mask;
            int was_shift = min(x, y);
            int new_shift = min(new_x, y);
            new_mask >>= new_shift - was_shift;
            new_mask ^= 1 << new_x - new_shift;

            int new_y = y;
            int score = a[new_x] - rec(new_y, new_x - new_y, new_mask);
            umax(ans, score);
        }

        if(ans == -inf) {
            if(x == max(x, y)) ans = -rec(y, x - y, mask);
            else ans = -suff[y + 1];
        }

        return dp[i][d + B][mask] = ans;
    };
    cout << rec(0, 1, 3) << '\n';
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int ttt = 1;
    cin >> ttt;
    while(ttt--) {
        solve();
    }
}
