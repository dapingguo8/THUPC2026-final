#include "testlib.h"
#include "choices.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
using namespace std;
#define cmax(_a, _b) (_a < (_b) ? _a = (_b) : 0)
const long long MAXN = 1000000000000ll;
const int MAXT = 1000, MAXL = 5000, MAXK = 25, alllen = 47537, keytest = 1;
const int nprm = 15, prm[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
const long long keys[] = {
	322215439800ll, 644430879600ll, 1803360, 4901000, 9802000, 89489407, 102066120, 203942200, 252645135, 435356467, 868949900, 870712934, 926512314, 1306069401, 1741425868, 1853024628, 2176782335ll, 4042322160ll, 5528356860ll,
	8191, 
	528298130880ll, 76415917656ll, 75820565080ll, 64677154575ll, 34093383807ll, 33318534175ll,
	22754225195ll, 45508450390ll, 68262675585ll, 91016900780ll, 113771125975ll, 136525351170ll, 159279576365ll, 182033801560ll,
	204788026755ll, 488671834567ll
};
const long long splits[] = {0, 19, 20, 26, 34, 36};
// vector<long long> allchoices;
// vector<int> allweights;
struct Info {
	long long key;
	int val;
	inline bool operator < (const Info &x) const {
		return key < x.key;
	}
};
int randByWeights(const vector<int> &weights) {
	int i, len = weights.size();
	long long sum = 0, r;
	for (auto w : weights) sum += w;
	r = rnd.next(sum);
	for (i = 0; i < len; ++i) {
		if (r < weights[i]) break;
		r -= weights[i];
	}
	return i;
}
struct BaseCollector {
	vector<Info> candidates;
	vector<long long> choices;
	vector<int> weights;
	void sortCandidates() {
		sort(candidates.begin(), candidates.end());
		return ;
	}
	long long choice() const {
		return choices[rnd.next(choices.size())];
	}
	long long choiceWeighted() const {
		return choices[randByWeights(weights)];
	}
	long long choiceByArg(const unsigned int i) const {
		return choices[(378520157llu * i) % choices.size()];
	}
	vector<long long> subsetWeighted(long long quota, int maxsize, const vector<long long> &exclude) {
		if (!is_sorted(choices.begin(), choices.end())) {
			candidates.clear();
			auto itc = choices.begin();
			auto itw = weights.begin();
			for (; itc != choices.end() && itw != weights.end(); ++itc, ++itw) {
				candidates.push_back((Info){*itc, *itw});
			}
		}
		long long sumw = 0, r;
		int i, len = choices.size();
		while (len && choices[len - 1] > quota) --len;
		vector<long long> ret;
		vector<int> vis(len, 0);
		unordered_set<long long> exclmap;
		for (const auto x : exclude) exclmap.insert(x);
		for (i = 0; i < len; ++i) {
			if (exclmap.find(choices[i]) != exclmap.end()) {
				vis[i] = 1;
			}
			else {
				sumw += weights[i];
			}
		}
		while (maxsize--) {
			r = rnd.next(sumw);
			for (i = 0; i < len; ++i) {
				if (vis[i] == 0) {
					if (r < weights[i]) break;
					r -= weights[i];
				}
			}
			ret.push_back(choices[i]);
			vis[i] = 1;
			quota -= choices[i];
			sumw -= weights[i];
			while (len && choices[len - 1] > quota) {
				--len;
				if (vis[len] == 0) sumw -= weights[len];
			}
			// fprintf(stderr, "[%d %lld %lld]\n", len, sumw, quota);
			if (len == 0 || sumw == 0) break;
		}
		return ret;
	}
	vector<long long> getLast(int T) const {
		vector<Info> tmpc = candidates;
		vector<long long> ret;
		sort(tmpc.begin(), tmpc.end(), [](const Info &a, const Info &b){
			return a.val == b.val ? (a.key > b.key) : (a.val > b.val);
		});
		while (T--) ret.push_back(tmpc[T].key);
		return ret;
	}
};
struct CompositeCollector : BaseCollector {
	long long dfs_lim, argmax;
	int maxdiv;
	double dfs_tol;
	CompositeCollector() {
		CompositeCollector(MAXN, 1);
	}
	CompositeCollector(long long lim, double tol) {
		argmax = maxdiv = 0;
		dfs_lim = lim;
		dfs_tol = tol;
		dfs(1, 0, 1);
		sortCandidates();
		for (auto c : candidates) {
			choices.push_back(c.key);
			weights.push_back(c.val * c.val);
		}
	}
	void filter_candidates(int threshold) {
		vector<Info> newc;
		for (auto x : candidates) {
			if (x.val >= threshold) {
				newc.push_back(x);
			}
		}
		candidates = newc;
		return ;
	}
	void dfs(long long prod, int i, int cnt) {
		long long tmp = prod;
		int p, maxp;
		if (cnt > maxdiv) {
			// fprintf(stderr, "[Update] %lld %d\n", prod, cnt);
			argmax = prod;
			maxdiv = cnt;
			filter_candidates(cnt * dfs_tol);
			candidates.push_back((Info){prod, cnt});
		}
		else if (cnt >= maxdiv * dfs_tol) {
			// fprintf(stderr, "[Info] %lld %d\n", prod, cnt);
			candidates.push_back((Info){prod, cnt});
		}
		if (i == nprm) return ;
		for (maxp = 0; maxp <= 63; ++maxp) {
			tmp *= prm[i];
			if (tmp >= dfs_lim) break;
		}
		// fprintf(stderr, "%lld %d %d: %d\n", prod, i, cnt, maxp); fflush(stderr);
		if (maxp == 0) return ;
		if (i >= 3 && (cnt << maxp) < maxdiv * dfs_tol) {	
			// if ((cnt << maxp) < maxdiv) 
			return ;
		}
		prod = tmp / prm[i];
		for (p = maxp; p >= 0; --p) {
			dfs(prod, i + 1, cnt * (p + 1));
			prod /= prm[i];
		}
		return ;
	}
	void summary() const {
		double sumc = 0.0, sums = 0.0;
		long long sumw = 0;
		for (const auto &c : candidates) {
			sumc += c.key;
			sums += sqrt(c.key);
			sumw += c.val;
		}
		fprintf(stderr, "Total = %d Mean n = %lf Mean sqrt = %lf\n n / lim = %lf Mean d(n) = %lf\n", candidates.size(), sumc / candidates.size(), sums / candidates.size(), sumc / candidates.size() / dfs_lim, 1.0 * sumw / candidates.size());
		return ;
	}
};
struct TidyPair {
	int b, p;
	inline bool operator < (const TidyPair &x) const {
		return b == x.b ? (p > x.p) : b < x.b;
	}
	bool imply(const TidyPair &x) const {
		if (b == x.b) return true;
		if (b > x.b || p % x.p) return false;
		int exp, tmp = x.b;
		for (exp = 0; tmp > 1; ++exp) {
			if (tmp % b) return false;
			tmp /= b;
		}
		return (p / x.p) % exp == 0;
	}
};
struct PairEvaluator {
	vector<TidyPair> v;
	PairEvaluator() {
		v.clear();
	}
	void insert(const TidyPair &t) {
		v.push_back(t);
	}
	void reduce() {
		vector<TidyPair> newv;
		sort(v.begin(), v.end());
		for (const auto &p : v) {
			int ind = 1;
			for (const auto &q : newv) {
				if (q.imply(p)) {
					ind = 0;
					break;
				}
			}
			if (ind) newv.push_back(p);
		}
		v = newv;
		return ;
	}
	bool unique() {
		// reduce();
		return v.size() == 1;
	}
	bool iskey() const {
		int find4 = 0;
		for (const auto &p : v) {
			if (p.p >= 7) return true;
			if (p.p >= 4) {
				if (v.size() >= 3 || find4) return true;
				find4 = 1;
			}
		}
		return false;
	}
	int score() const {
		int maxb = 0, maxp = 0;
		for (const auto &p : v) {
			cmax(maxb, p.b);
			if (maxp >= 4 && p.p >= 4) return 20250512;
			cmax(maxp, p.p);
		}
		if (v.size() >= 3 || maxp >= 7) return 20250512;
		if (maxp <= 3) return 100 + sqrt(maxb);
		if (maxp == 4) return 2 * 250617 + 25 * maxb;
		return 2 * 250618 + 25000 * maxb;
	}
	void print() const {
		for (const auto &p : v) {
			fprintf(stderr, "%d %d\n", p.b, p.p);
		}
		return ;
	}
};
struct GeometricEnumerator {
	unordered_map<long long, PairEvaluator> pairs;
	GeometricEnumerator() {
		FILE *finit = fopen("filter.out", "r");
		long long n;
		int tot;
		fscanf(finit, "%d", &tot);
		while (--tot) {
			fscanf(finit, "%lld", &n);
			pairs[n];
		}
	}
	int gen(int b, int p) {
		long long geo = 1, pow = b, bb, n, val;
		int d, i, tmp;
		for (i = 1; i < p; ++i) {
			geo += pow;
			if (geo > MAXN) return 0;
			pow *= b;
		}
		for (d = 1; d <= 10000000; ++d) {
			tmp = d;
			bb = 1;
			n = 0;
			while (tmp) {
				val = geo * (tmp % b);
				if (MAXN / bb < val) return d - 1;
				n += val * bb;
				if (n > MAXN) return d - 1;
				tmp /= b;
				if (MAXN / bb < pow && tmp) return d - 1;
				bb *= pow;
			}
			auto it = pairs.find(n);
			if (it != pairs.end()) {
				it -> second.insert((TidyPair){b, p});
			}
		}
		return d;
	}
	void process() {
		long long cnt = 0;
		int tmp, tot = 0;
		FILE *fall, *fkey;
		for (int b = 2; b <= 1000000; ++b) {
			for (int p = 3; p <= 63; ++p) {
				tmp = gen(b, p);
				if (tmp == 0) break;
				cnt += tmp;
			}
		}
		// fall = fopen("choices_all.txt", "w");
		fkey = fopen("choices_key.txt", "w");
		vector<long long> keys;
		for (auto it = pairs.begin(); it != pairs.end(); ++it) {
			it -> second.reduce();
			if (!(it -> second.unique())) {
				// fprintf(fall, "%lld %d\n", it -> first, it -> second.score());
				// if (it -> second.iskey()) fprintf(fkey, "%lld\n", it -> first);
				if (it -> second.iskey()) {
					keys.push_back(it->first);
				}
				// allchoices.push_back(it -> first);
				// allweights.push_back(it -> second.score());
			}
		}
		sort(keys.begin(), keys.end());
		for (const auto x : keys) {
			fprintf(fkey, "%lld\n", x);
			fprintf(stderr, "%lld %d\n", x, pairs[x].v.size());
			pairs[x].print();
		}
		// fprintf(stderr, "tot = %d\n", tot);
		return ;
	}
};
struct GeometricCollector : BaseCollector {
	GeometricCollector() {
		long long n;
		int tot = alllen, w;
		while (tot--) {
			candidates.push_back((Info){allchoices[tot], allweights[tot]});
		}
		sortCandidates();
		for (const auto &c : candidates) {
			choices.push_back(c.key);
			weights.push_back(c.val);
		}
	}
};
void genMax() {
	printf("1\n%lld\n", MAXN);
	return ;
}
void genMaxm1() {
	printf("2\n%lld\n1\n", MAXN - 1);
	return ;
}
void printCase(const vector<long long> ns) {
	printf("%d\n", ns.size());
	for (auto n : ns) printf("%lld\n", n);
	return ;
}
void genAvr(int T = MAXT) {
	vector<long long> ns = rnd.partition(T, MAXN);
	printCase(ns);
	return ;
}
void genLargeAvr() {
	genAvr(10);
	return ;
}
void genDistinct(long long nlim = MAXT) {
	int T = MAXT;
	vector<long long> ns;
	if (nlim == MAXT) {
		ns = rnd.perm(MAXT, 1ll);
	}
	else {
		if (T * nlim > MAXN) nlim = MAXN / T;
		ns = rnd.distinct(MAXT, 1ll, nlim);
	}
	printCase(ns);
	return ;
}
void genSmall(int ratio) {
	genDistinct(ratio * MAXT);
	return ;
}
void genWithOne(long long n) {
	vector<long long> ns = rnd.partition(MAXT - 1, MAXN - n);
	ns.insert(next(ns.begin(), rnd.next(MAXT)), n);
	printCase(ns);
	return ;
}
void genWithVec(vector<long long> &v, int tot = MAXT) {
	int t = tot - v.size();
	long long sum = 0;
	for (auto x : v) sum += x;
	// vector<long long> ns = rnd.partition(MAXT - v.size(), MAXN - sum);
	CompositeCollector cc((1.0 + 0.25 * (t > 10 ? t : 0) / MAXT) * (MAXN - sum) / t, 0.5);
	vector<long long> ns = cc.getLast(t);
	ns.insert(ns.end(), v.begin(), v.end());
	shuffle(ns.begin(), ns.end());
	printCase(ns);
	return ;
}
void genMaxP() {
	long long n = 1;
	while ((n << 1) < MAXN) n <<= 1;
	genWithOne(n - 1);
	return ;
}
void genGeometric(int b) {
	long long sumn = 0, n = b + 1, pow = b;
	vector<long long> ns;
	while (sumn + n < MAXN) {
		ns.push_back(n);
		sumn += n;
		pow *= b;
		n += pow;
	}
	genWithVec(ns);
	return ;
}
void genCompositeWeighted(long long nlim = MAXN, double ratio = 1.0) {
	CompositeCollector cc(nlim, ratio);
	long long cn = cc.choiceWeighted();
	vector<long long> ns(1, cn);
	// fprintf(stderr, "%lld\n", cn);
	genWithVec(ns);
	return ;
}
void genGeometricPrecalc(int id, int gt = 0, long long buffer = 10000000000ll) {
	vector<long long> ns, keyns;
	long long sumkey = 0;
	for (int i = splits[id - 1]; i < splits[id]; ++i) {
		sumkey += keys[i];
		keyns.push_back(keys[i]);
	}
	if (gt) {
		GeometricCollector gc;
		ns = gc.subsetWeighted(MAXN - sumkey - buffer, gt, keyns);
	}
	ns.insert(ns.end(), keyns.begin(), keyns.end());
	genWithVec(ns);
	return ;
}
void genTemp() {
	printf("4\n7509285\n55828853808\n89489407\n124548330543\n");
}
int main(int argc, char* argv[]){
	registerGen(argc, argv, 1);
	// GeometricEnumerator e;
	// e.process();
	/*
	vector<long long> v{100000, 1000000, 10000000, 100000000};
	for (const auto x : v) {
		for (double tol = 0.5; tol < 1.05; tol += 0.1) {
			fprintf(stderr, "%lld %lf\n", x, tol);
			auto *cc = new CompositeCollector(x, tol);
			cc -> summary();
			delete cc;
		}
	}
	*/
	switch (atoi(argv[1])) {
		case 1: genSmall(atoi(argv[2])); break;
		case 2: genMax(); break;
		case 3: genMaxm1(); break;
		case 4: genMaxP(); break;
		case 5: genAvr(); break;
		case 6: genLargeAvr(); break;
		case 7: genCompositeWeighted(MAXN, (atoi(argv[2]) == 1 ? 0.99 : 0.9)); break;
		case 8: genGeometric(atoi(argv[2])); break;
		case 9: genGeometricPrecalc(atoi(argv[2]), MAXT - 1); break;
		case 10: genGeometricPrecalc(atoi(argv[2])); break;
	}
	return 0;
}
