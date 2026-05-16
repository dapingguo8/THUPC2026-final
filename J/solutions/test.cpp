#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stack>
#include <bitset>
#include <cstring>

using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 3005;

int n, q;
vector<string> adj;
vector<int> deg;
vector<bitset<MAXN>> M;
vector<vector<int>> S;
vector<vector<bool>> c;
vector<int> original_index;
vector<int> parent;
vector<vector<int>> children;
vector<int> root_children;
vector<long long> pow2;
vector<long long> ans;
struct CompareBySize {
    const vector<vector<int>>& S_ref; // 保存对外部 S 的引用

    // 构造函数，接收 S 的引用
    CompareBySize(const vector<vector<int>>& s) : S_ref(s) {}

    // 重载 () 运算符，用于比较
    bool operator()(int a, int b) const {
        return S_ref[a].size() < S_ref[b].size();
    }
};

struct Op {
    enum Type { SET_VALID, INSERT } type;
    int r;
    bitset<MAXN> old_coeff;
    bool old_rhs;
    int old_rank;
    Op(Type t) : type(t) {}
    Op(Type t, int r_, bitset<MAXN> oc, bool orh, int ork) : type(t), r(r_), old_coeff(oc), old_rhs(orh), old_rank(ork) {}
};

vector<pair<bitset<MAXN>, bool>> basis;
int rank_;
bool valid_;
vector<bool> in_S;

void dfs(int k) {
    if (k == -1) {
        for (int child : root_children) {
            dfs(child);
        }
        return;
    }

    vector<int> added_elements;
    for (int i : S[k]) {
        if (!in_S[i]) {
            added_elements.push_back(i);
        }
    }

    for (int i : added_elements) {
        in_S[i] = true;
    }

    vector<Op> ops;

    for (int i : added_elements) {
        if (!valid_) break;

        bitset<MAXN> tmp_coeff = M[i];
        bool tmp_rhs = c[k][i];

        for (int r = 1; r <= n; ++r) {
            if (tmp_coeff[r]) {
                if (basis[r].first.any()) {
                    tmp_coeff ^= basis[r].first;
                    tmp_rhs ^= basis[r].second;
                } else {
                    break;
                }
            }
        }

        if (tmp_coeff.none()) {
            if (tmp_rhs) {
                if (valid_) {
                    ops.emplace_back(Op::SET_VALID);
                    valid_ = false;
                }
            }
        } else {
            int r = 1;
            while (r <= n &&!tmp_coeff[r]) {
                ++r;
            }
            ops.emplace_back(Op::INSERT, r, basis[r].first, basis[r].second, rank_);
            basis[r].first = tmp_coeff;
            basis[r].second = tmp_rhs;
            rank_++;
        }
    }

    if (!valid_) {
        ans[original_index[k]] = 0;
    } else {
        ans[original_index[k]] = pow2[n - rank_];
    }

    for (int child : children[k]) {
        dfs(child);
    }

    reverse(ops.begin(), ops.end());
    for (const Op& op : ops) {
        if (op.type == Op::SET_VALID) {
            valid_ = true;
        } else if (op.type == Op::INSERT) {
            basis[op.r].first = op.old_coeff;
            basis[op.r].second = op.old_rhs;
            rank_ = op.old_rank;
        }
    }

    for (int i : added_elements) {
        in_S[i] = false;
    }
}

int main() {
    cin >> n >> q;

    adj.resize(n);
    deg.resize(n + 1, 0);
    M.resize(n + 1);

    for (int i = 0; i < n; ++i) {
        cin >> adj[i];
        for (char ch : adj[i]) {
            if (ch == '1') {
                deg[i + 1]++;
            }
        }
        deg[i + 1] %= 2;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j) {
                M[i][j] = deg[i];
            } else {
                M[i][j] = (adj[i - 1][j - 1] == '1');
            }
        }
    }

    S.resize(q);
    c.resize(q, vector<bool>(n + 1));
    original_index.resize(q);

    for (int k = 0; k < q; ++k) {
        string s;
        cin >> s;
        original_index[k] = k;
        for (int i = 1; i <= n; ++i) {
            char ch = s[i - 1];
            if (ch!= '?') {
                S[k].push_back(i);
                int b = (ch == '1')? 1 : 0;
                c[k][i] = (b + deg[i]) % 2;
            }
        }
    }

    vector<int> order(q);
    for (int k = 0; k < q; ++k) {
        order[k] = k;
    }

    sort(order.begin(), order.end(), CompareBySize(S));

    vector<stack<int>> st(n + 1);
    parent.resize(q, -1);

    for (int idx : order) {
        if (!S[idx].empty()) {
            int i = S[idx][0];
            if (!st[i].empty()) {
                parent[idx] = st[i].top();
            }
        }
        for (int i : S[idx]) {
            st[i].push(idx);
        }
    }

    children.resize(q);
    for (int k = 0; k < q; ++k) {
        if (parent[k] == -1) {
            root_children.push_back(k);
        } else {
            children[parent[k]].push_back(k);
        }
    }

    pow2.resize(n + 1);
    pow2[0] = 1;
    for (int i = 1; i <= n; ++i) {
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }

    ans.resize(q);
    basis.resize(n + 2);
    rank_ = 0;
    valid_ = true;
    in_S.resize(n + 1, false);

    dfs(-1);

    for (int k = 0; k < q; ++k) {
        cout << ans[k] << '\n';
    }

    return 0;
}
