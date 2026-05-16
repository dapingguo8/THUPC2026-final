#include <iostream>
#include <vector>
#include <string>
#include <bitset>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 3005;

int n, q;
string adj_str[MAXN];
int deg[MAXN];
bitset<MAXN + 1> A[MAXN]; 
long long pow2[MAXN];

int main() {
    pow2[0] = 1;
    for (int i = 1; i < MAXN; ++i) {
        pow2[i] = pow2[i - 1] * 2 % MOD;
    }

    cin >> n >> q;
    for (int i = 0; i < n; ++i) {
        cin >> adj_str[i];
    }

    for (int i = 0; i < n; ++i) {
        deg[i] = 0;
        for (int j = 0; j < n; ++j) {
            if (adj_str[i][j] == '1') {
                deg[i]++;
            }
        }
        deg[i] %= 2;
        A[i].reset();
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                A[i][j] = deg[i];
            } else {
                A[i][j] = (adj_str[i][j] == '1');
            }
        }
    }

    while (q--) {
        string s;
        cin >> s;

        vector<bitset<MAXN + 1>> equations;

        for (int i = 0; i < n; ++i) {
            if (s[i] == '?') continue;

            int s_i = s[i] - '0';
            int b_i = (deg[i] + s_i) % 2;

            bitset<MAXN + 1> eq = A[i];
            eq[MAXN] = b_i;
            equations.push_back(eq);
        }
        vector<bitset<MAXN + 1>> basis(MAXN);
        int rank = 0;
        bool has_solution = true;

        for (auto &eq : equations) {
            bitset<MAXN + 1> cur = eq;

            for (int r = 0; r < n; ++r) {
                if (cur[r]) {
                    if (basis[r].none()) {
                        basis[r] = cur;
                        rank++;
                        break;
                    } else {
                        cur ^= basis[r];
                    }
                }
            }
            bool all_zero_coeff = true;
            for (int r = 0; r < n; ++r) {
                if (cur[r]) {
                    all_zero_coeff = false;
                    break;
                }
            }
            if (all_zero_coeff && cur[MAXN]) {
                has_solution = false;
            }
        }
        if (!has_solution) {
            cout << "0\n";
        } else {
            cout << pow2[n - rank] << "\n";
        }
    }

    return 0;
}
