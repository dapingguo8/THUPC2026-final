#include <bits/stdc++.h>
using namespace std;

int main() {
    int cnt = 0;
    cout << 7512 << '\n';
    for (int n = 1; n <= 4; n++) {
        for (int k = 1; k <= n; k++) {
            for (int p = 2; p <= 4; p++) {
                for (int q = p + 1; q <= 5; q++) {
                    vector<int> a(n);
                    auto dfs = [&](auto self, int dep) {
                      if (dep == n) {
                        cout << n << ' ' << k << ' ' << p << ' ' << q << '\n';
                        cnt++;
                        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
                        return;
                      }
                      for (int i = 2; i <= 5; i++) {
                          a[dep] = i;
                          self(self, dep + 1);
                      }
                    };
                    dfs(dfs, 0);
                }
            }
        }
    }
}