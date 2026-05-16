#include <cstdio>
#include <cmath>
using namespace std;
int check(long long n, long long b, int p) {
	while (n) {
		long long r = n % b;
		n /= b;
		for (int i = 1; i < p; ++i) {
			if (n % b != r) return 0;
			n /= b;
		}
	}
	return 1;
}
int main(){
	long long n, k, d2, pow;
	int T, i, j, tmp, ans;
	scanf("%d", &T);
	while (T--) {
		scanf("%lld", &n);
		if (n <= 2) {
			puts("0");
			continue;
		}
		ans = 0;
		for (i = 2; 1ll * i * i <= n; ++i) {
			pow = i;
			for (j = 2; j <= 63; ++j) {
				ans += check(n, i, j);
				pow *= i;
				if (pow > n) break;
			}
		}
		tmp = i;
		for (i = 1; 1ll * i * i <= n; ++i) {
			if (n % i == 0) {
				// ii
				k = n / i - 1;
				if (i < k && k >= tmp) ++ans; //, fprintf(stderr, "%d -> %lld 2\n", i, k);
			}
		}
		printf("%d\n", ans);
	}
	return 0;
}