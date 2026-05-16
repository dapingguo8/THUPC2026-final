#include <bits/stdc++.h>
using namespace std;
const int N = 2e5 + 5;
int T, n, ql[N], qr[N], tpl, tpr, cnt;
struct point {
    int x, y, id;
    bool operator<(const point &other) const {
        return y < other.y;
    }
} p[N];
struct triangle { int a, b, c; } ans[N << 1];
int main() {
    scanf("%d", &T);
    while (T--) {
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) 
            scanf("%d%d", &p[i].x, &p[i].y), p[i].id = i;
        sort(p + 1, p + n + 1);
        cnt = 0;
        ql[1] = qr[1] = 1;
        tpl = tpr = 1;
        for (int i = 2; i <= n; i++) {
            while (tpl && p[i].x < p[ql[tpl]].x) {
                if (tpl >= 2) ans[++cnt] = triangle{p[i].id, p[ql[tpl]].id, p[ql[tpl - 1]].id};
                tpl--;
            }
            ql[++tpl] = i;
            while (tpr && p[i].x > p[qr[tpr]].x) {
                if (tpr >= 2) ans[++cnt] = triangle{p[i].id, p[qr[tpr]].id, p[qr[tpr - 1]].id};
                tpr--;
            }
            qr[++tpr] = i;
        }
        printf("%d\n", cnt);
        for (int i = 1; i <= cnt; i++) 
            printf("%d %d %d\n", ans[i].a, ans[i].b, ans[i].c);
    }
    return 0;
}