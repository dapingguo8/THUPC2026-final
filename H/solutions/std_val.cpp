#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e6 + 5;
int o, n, m, c[N], mxt; ll ans, sum; bool vst[N];
int main() {
    scanf("%d%d%d", &o, &n, &m);
    for (int i = 1; i <= m; i++) scanf("%d", &c[i]), vst[c[i]] = 1;
    int cnt = 0;
    for (int i = n; i >= 1; i--)
        if (vst[i]) c[++cnt] = i;
    for (int i = 1; i <= m; i++) {
        sum += c[i];
        if (sum - 1ll * i * i / 4 > ans)
            ans = sum - 1ll * i * i / 4, mxt = i;
    } 
    printf("%lld\n", ans);
    if (o == 0) {
        for (int i = 1; 2 * i - 1 <= mxt; i++)
            for (int j = 1; j <= c[2 * i - 1]; j++)
                printf("%d %d\n", i, n - j + 1);
        for (int i = 1; 2 * i <= mxt; i++)
            for (int j = (mxt + 3) / 2; j <= c[2 * i]; j++)
                printf("%d %d\n", j, n - i + 1);
    } 
    return 0;
}