#include<bits/stdc++.h>
using namespace std;
typedef pair<int, int> pii;
const int N = 1e5 + 5, M = 3e5 + 5, L = 1005;
int n, m, B, c[N], bit[N], ans[M]; vector<int> vc[N];
struct upd { int c, ide; }; vector<upd> vu[N];
struct qry { int l, id; }; vector<qry> vq[N];
struct qr {int l, r, id; } q[M], nq[M]; 
struct DSU {
	int n; vector<int> fa, sz;
	void Init(int n) {
		this->n = n;
		fa.clear(), sz.clear(), fa.reserve(n + 1), sz.reserve(n + 1);
		for (int i = 0; i <= n; i++) fa.push_back(i), sz.push_back(1);
	}
	int Find(int x) { return fa[x] == x ? x : fa[x] = Find(fa[x]); }
	int Merge(int x, int y) {
		x = Find(x), y = Find(y);
		if (x == y) return 0;
		if (sz[x] > sz[y]) swap(x, y);
		fa[x] = y, sz[y] += sz[x];
		return y;
	}
	void Reset(vector<int> &involved) {
		for (int i: involved) fa[i] = i, sz[i] = 1;
	}
};
struct SSolver {
	vector<pair<int, int> > vupd[N];
	int n, B, b[N], rb[L], cntB, sb[L], a[N];
	void Init(int n) {
		this->n = n, this->B = sqrt(n);
		for (int i = 1; i <= n; i++) b[i] = (i - 1) / B + 1, rb[b[i]] = i;
		cntB = b[n];
	} 
	void update(int x, int v) { sb[b[x]] += v, a[x] += v; }
	int query(int x) {
		int res = 0;
		for (int i = b[x] + 1; i <= cntB; i++) res += sb[i];
		for (int i = x; i <= rb[b[x]]; i++) res += a[i];
		return res;
	}
	void Solve(vector<qry> *vq, int *ans) {
		for (int i = 1; i <= n; i++) {
			for (auto u: vupd[i]) update(u.first, u.second);
			for (auto q: vq[i]) ans[q.id] += query(q.l);
		}
	}
} ssolver;
struct iTree {
	int in, uniqpos, blackn; vector<int> black, parity, disc, prev, nxt; DSU dsu, dsutmp;
	struct edge { 
		int x, y, l, r;
		friend bool operator<(const edge &e, const edge &f) { return e.l > f.l; } 
	}; vector<edge> ve; vector<vector<edge> > vel, ver;
	void Discretize(bool reserv) {
		for (auto e: ve) disc.push_back(e.l), disc.push_back(e.r);
		sort(disc.begin(), disc.end()), uniqpos = unique(disc.begin(), disc.end()) - disc.begin();
		for (auto &e: ve) {
			e.l = lower_bound(disc.begin(), disc.begin() + uniqpos, e.l) - disc.begin();
			e.r = lower_bound(disc.begin(), disc.begin() + uniqpos, e.r) - disc.begin();
		}
		if (reserv) {
			prev.resize(n), nxt.resize(n);
			for (int i = 0; i < uniqpos; i++) {
				int l = disc[i], r = (i + 1 < uniqpos ? disc[i + 1] : n);
				for (int j = l; j < r; j++) prev[j] = i;
			}
			for (int i = 0; i < uniqpos; i++) {
				int l = (i ? disc[i - 1] : 0), r = disc[i];
				for (int j = r; j > l; j--) nxt[j] = i;
			}
		}
		ver.resize(uniqpos), vel.resize(uniqpos);
		for (auto e: ve) ver[e.r].push_back(e), vel[e.l].push_back(e);
	}
	void SSolve() {
		parity.resize(in + 1);
		auto res = new int[uniqpos * uniqpos]();
		for (int l = 0; l < uniqpos; l++) {
			dsu.Init(in);
			int cntodd = 0;
			for (int i = 1; i <= in; i++) parity[i] = black[i];
			for (int r = l; r < uniqpos; r++) {
				for (auto e: ver[r]) if (e.l >= l) {
					int x = dsu.Find(e.x), y = dsu.Find(e.y);
					if (parity[x] && parity[y]) cntodd += 2;
					parity[dsu.Merge(x, y)] = parity[x] ^ parity[y];
				}
				res[l * uniqpos + r] = cntodd;
			}
		}
		for (int l = 0; l < uniqpos - 1; l++)
			for (int r = uniqpos - 1; r > l; r--)
				res[l * uniqpos + r] -= res[(l + 1) * uniqpos + r] + res[l * uniqpos + r - 1] 
									    - res[(l + 1) * uniqpos + r - 1];
		for (int l = 0; l < uniqpos; l++)
			for (int r = l; r < uniqpos; r++)
				ssolver.vupd[disc[r]].push_back(make_pair(disc[l], res[l * uniqpos + r]));
		delete[] res;
	}
	void LSolve() {
		int cm = 0;
		for (int i = 1; i <= m; i++) {
			if (q[i].l > disc[uniqpos - 1] || q[i].r < disc[0]) continue;
			int nl = nxt[q[i].l], nr = prev[q[i].r];
			if (nl > nr) continue;
			nq[++cm] = (qr){nl, nr, q[i].id};
		}
		if (!cm) return;
		int B = (in + uniqpos) / sqrt(cm), cntB = 1;
		if (!B) B = 1;
		auto b = new int[uniqpos], rb = new int[uniqpos];
		for (int i = 0, sw = 0; i < uniqpos; i++) {
			b[i] = cntB, rb[b[i]] = i;
			if ((sw += vel[i].size() + 1) >= B) cntB++, sw = 0;
		}
		cntB = b[uniqpos - 1];
		auto vnq = new vector<qr>[cntB + 1];
		dsutmp.Init(in); vector<int> involved, involvedparity;
		parity.resize(in + 1);
		for (int i = 1; i <= in; i++) parity[i] = black[i];
		for (int i = 1; i <= cm; i++) {
			if (nq[i].r < rb[b[nq[i].l]]) {
				int cntodd = 0;
				for (int j = nq[i].l; j <= nq[i].r; j++)
					for (auto e: vel[j]) if (e.r <= nq[i].r) {
						int x = dsutmp.Find(e.x), y = dsutmp.Find(e.y);
						involved.push_back(e.x), involved.push_back(e.y);
						if (parity[x] && parity[y]) cntodd += 2;
						parity[dsutmp.Merge(x, y)] = parity[x] ^ parity[y];
					}
				ans[nq[i].id] += cntodd;
				dsutmp.Reset(involved);
				for (int j: involved) parity[j] = black[j];
				involved.clear();
			}
			else vnq[b[nq[i].l]].push_back(nq[i]);
		}
		for (int i = 1; i <= cntB; i++) {
			int s = rb[i], r = s, cntodd = 0;
			dsu.Init(in);
		    for (int j = 1; j <= in; j++) parity[j] = black[j];
			for (qr q: vnq[i]) {
				while (r <= q.r) {
					for (auto e: ver[r]) if (e.l >= s) {
						int x = dsu.Find(e.x), y = dsu.Find(e.y);
						if (parity[x] && parity[y]) cntodd += 2;
						parity[dsu.Merge(x, y)] = parity[x] ^ parity[y];
					}
					r++;
				}
				int tmpodd = 0;
				for (int l = s - 1; l >= q.l; l--) 
					for (auto e: vel[l]) if (e.r <= q.r) {
						int x = dsu.Find(e.x), y = dsu.Find(e.y);
						involved.push_back(x), involved.push_back(y);
						involvedparity.push_back(parity[x]), involvedparity.push_back(parity[y]);
						x = dsutmp.Find(x), y = dsutmp.Find(y);
						if (parity[x] && parity[y]) tmpodd += 2;
						parity[dsutmp.Merge(x, y)] = parity[x] ^ parity[y];
					}
				dsutmp.Reset(involved);
				for (int j = involved.size(); j; j--)
					parity[involved[j - 1]] = involvedparity[j - 1];
				involved.clear(), involvedparity.clear();
				ans[q.id] += cntodd + tmpodd;
			}
		}
		delete[] b, rb, vnq;
	}
} iT[N];
struct Tree {
	int n, H, hd[N], to[N << 1], w[N << 1], nxt[N << 1], tot;
	int fa[N][20], mx[N][20], mn[N][20], dep[N], sz[N], id[N], cnt, istk[N];
	int stk[N], tp;
	bool cmp(const int &x, const int &y) { return id[x] < id[y]; }
	void add(int x, int y, int v) { 
		to[++tot] = y, w[tot] = v, nxt[tot] = hd[x], hd[x] = tot; 
	}
	void Init(int n) {
		this->n = n;
		for (int i = 1, x, y; i < n; i++) {
			scanf("%d%d", &x, &y);
			add(x, y, i), add(y, x, i);
		}
		dfs(1, 0, 0);
		while ((1 << H) < n) H++;
	}
	void dfs(int x, int Fa, int v) {
		id[x] = ++cnt, sz[x] = 1, fa[x][0] = Fa, mx[x][0] = mn[x][0] = v;
		for (int i = 1; (1 << i) <= dep[x]; i++) {
			fa[x][i] = fa[fa[x][i - 1]][i - 1];
			mx[x][i] = max(mx[x][i - 1], mx[fa[x][i - 1]][i - 1]);
			mn[x][i] = min(mn[x][i - 1], mn[fa[x][i - 1]][i - 1]);
		}
		for (int i = hd[x], y; i; i = nxt[i])
			if ((y = to[i]) != Fa) dep[y] = dep[x] + 1, dfs(y, x, w[i]), sz[x] += sz[y];
	}
	int lca(int x, int y) {
		if (dep[x] < dep[y]) swap(x, y);
		int dh = dep[x] - dep[y];
		for (int i = H; i >= 0; i--) 
			if (dh >= (1 << i)) x = fa[x][i], dh -= (1 << i);
		if (x == y) return x;
		for (int i = H; i >= 0; i--)
			if (fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
		return fa[x][0];
	}
	pair<int, int> minmaxw(int x, int h) {
		int Mx = 0, Mn = N;
		for (int i = H; i >= 0; i--) 
			if (h >= (1 << i)) Mx = max(Mx, mx[x][i]), Mn = min(Mn, mn[x][i]), x = fa[x][i], h -= (1 << i);
		return make_pair(Mn, Mx);
	}
	void ITree(vector<int> vx, iTree *iT) {
		sort(vx.begin(), vx.end(), [this](int a, int b) { return cmp(a,b); });
		stk[tp = 1] = istk[1] = 1, iT->black.push_back(0), iT->black.push_back(0);
		int in = 1;
		for (auto x: vx) {
			if (x == 1) { iT->black[1] = 1, iT->blackn++; continue; }
			int y = lca(x, stk[tp]);
			while (tp >= 2 && dep[stk[tp - 1]] >= dep[y]) {
				int dh = dep[stk[tp]] - dep[stk[tp - 1]];
				pair<int, int> mnmx = minmaxw(stk[tp], dh);
				int l = mnmx.first, r = mnmx.second;
				iT->ve.push_back((iTree::edge){istk[tp], istk[tp - 1], l, r});
				tp--;
			}
			if (stk[tp] == y) {
				stk[++tp] = x, istk[tp] = ++in, iT->black.push_back(1), iT->blackn++;
				continue;
			}
			int dh = dep[stk[tp]] - dep[y];
			pair<int, int> mnmx = minmaxw(stk[tp], dh);
			int l = mnmx.first, r = mnmx.second;
			iT->ve.push_back((iTree::edge){istk[tp], ++in, l, r});
			stk[tp] = y, istk[tp] = in, iT->black.push_back(0);
			stk[++tp] = x, istk[tp] = ++in, iT->black.push_back(1);
		}
		while (tp > 1) {
			int dh = dep[stk[tp]] - dep[stk[tp - 1]];
			pair<int, int> mnmx = minmaxw(stk[tp], dh);
			int l = mnmx.first, r = mnmx.second;
			iT->ve.push_back((iTree::edge){istk[tp], istk[tp - 1], l, r});
			tp--;
		}
		iT->in = in;
	}
} T;
int main() {
	scanf("%d%d", &n, &m), B = sqrt(n);
	for (int i = 1; i <= n; i++) scanf("%d", &c[i]), vc[c[i]].push_back(i);
	T.Init(n);
	for (int i = 1, l, r; i <= m; i++) {
		scanf("%d%d", &l, &r);
		vq[r].push_back((qry){l, i});
		q[i] = (qr){l, r, i};
	}
	sort (q + 1, q + m + 1, [&](const qr &x, const qr &y){ return x.r < y.r; });
	for (int i = 1; i <= n; i++) 
		if (!vc[i].empty()) T.ITree(vc[i], &iT[i]);
	ssolver.Init(n);
	for (int i = 1; i <= n; i++) if (!vc[i].empty() && iT[i].in >= 2) {
		if (iT[i].in <= B) iT[i].Discretize(0), iT[i].SSolve();
		else iT[i].Discretize(1), iT[i].LSolve();
	}
	ssolver.Solve(vq, ans);
	for(int i = 1; i <= m; i++) printf("%d\n", n - ans[i]);
	return 0;
} 
