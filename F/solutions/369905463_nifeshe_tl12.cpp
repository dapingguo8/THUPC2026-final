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
const int MAX = 2e5 + 42;

random_device rd;
mt19937 gen(rd());
uniform_int_distribution<ll> dis(1, inf);

void solve() {
    int n;
    cin >> n;
    vector<int> a(n - 2);
    for(auto &i : a) {
        cin >> i;
    }
    a.insert(a.begin(), 0);
    a.insert(a.begin(), 0);
    unordered_map<int, int> dp;

    auto get_key = [&](int i, int j, int mask) {
        return mask * n * n + i * n + j;
    };

    auto suff = a; for(int i = n - 2; ~i; i--) suff[i] += suff[i + 1]; suff.push_back(0);

    function<int(int, int, int)> rec = [&](int i, int j, int mask) {
        if(dp.find(get_key(i, j, mask)) != dp.end()) return dp[get_key(i, j, mask)];

        int ans = -inf;
        auto have_visited = [&](int pos) {
            if(pos >= n) return true;
            if(pos > max(i, j)) return false;
            return (mask >> pos - min(i, j) & 1? true : false);
        };

        int sum = 0, cnt = 0;
        for(int k = j + 1; k <= i; k++) {
            if(!have_visited(k)) sum += a[k], cnt = 0;
            else cnt++;
            if(cnt == 4) break;
        }

        if(j < i) {
            if(cnt >= 3) ans = suff[i + 1] - sum;
            else if(cnt == 2 && j <= i - 3) ans = suff[i + 1] - sum;
            else if(cnt == 1 && j <= i - 6) ans = suff[i + 1] - sum;

            if(ans != -inf) return dp[get_key(i, j, mask)] = ans;
        }

        for(int delta = 1; delta <= 4; delta++) {
            if(have_visited(i + delta)) continue;

            int new_i = i + delta, new_j = j;
            int new_mask = mask;

            int was_shift = min(i, j);
            int new_shift = min(new_i, new_j);
            new_mask >>= new_shift - was_shift;
            new_mask ^= 1 << new_i - new_shift;

            int score = a[new_i] - rec(new_j, new_i, new_mask);
            umax(ans, score);
        }

        if(ans == -inf) {
            if(i == max(i, j)) {
                ans = -sum;
                assert(i == n - 1);
            }
            else ans = -suff[j + 1];
        }

        return dp[get_key(i, j, mask)] = ans;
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
