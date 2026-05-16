#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;
typedef long long ll;

void gen_spec(int id, vector<ll>& a, int& n) {
    if (id == 1) { n = 2; a = {2, 1}; }
    else if (id == 2) { n = 2; a = {1, 1}; }
    else if (id == 3) { n = 3; a = {2, 1, 1}; }
    else if (id == 4) { n = 3; a = {2, 2, 1}; }
    else if (id == 5) { n = 3; a = {4, 3, 1}; }
    else if (id == 6) { n = 4; a = {4, 3, 2, 1}; }
    else if (id == 7) { n = 4; a = {5, 3, 2, 1}; }
    else if (id == 8) { n = 4; a = {3, 2, 1, 1}; }
    else if (id == 9) { n = 4; a = {4, 4, 2, 1}; }
    else if (id == 10) { n = 4; a = {5, 4, 4, 1}; }
}

void gen_small(vector<ll>& a, int& n) {
    ll V_choices[] = {1, 2, 5, 10};
    n = rnd.next(2, 4);
    ll V = V_choices[rnd.next(0, 3)];
    a.resize(n);
    for (int i = 0; i < n; ++i) a[i] = rnd.next(1LL, V);
}

void gen_down(int N, vector<ll>& a, int& n) {
    n = rnd.next(2, N);
    a.resize(n);
    for (int i = 0; i < n; ++i) a[i] = n - i;
}

void gen_down_inc(int N, vector<ll>& a, int& n) {
    gen_down(N, a, n);
    int pos = rnd.next(0, n - 1);
    a[pos] += 1;
}

void gen_one(int N, vector<ll>& a, int& n) {
    n = rnd.next(2, N);
    a.assign(n, 1);
}

void gen_sim_down(int N, vector<ll>& a, int& n) {
    n = rnd.next(2, N);
    a.resize(n);
    for (int i = 0; i < n; ++i) {
        a[i] = n + 1 - i + rnd.next(-1, 1);
    }
}

void gen_rnd(int N, vector<ll>& a, int& n) {
    ll V_choices[] = {1, 2, 5, 10, 20, 50, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
    n = rnd.next(max(2, N - 2), N);
    ll V = V_choices[rnd.next(0, 13)];
    a.resize(n);
    for (int i = 0; i < n; ++i) a[i] = rnd.next(1LL, V);
}

void print_case(const vector<ll>& a, int n) {
    ll mx = *max_element(a.begin(), a.end());
    ll delta = rnd.next(0LL, 1000000000 - mx);
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        printf("%lld", a[i] + delta);
        if (i < n - 1) putchar(' ');
    }
    puts("");
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int o = opt<int>("o");
    int N = opt<int>("n");
    
    if (o == 0) {
    	puts("3\n2\n1 2\n2\n2 1\n3\n4 5 1");
    	return 0;
	}

    int t;
    if (o == 1 || o == 2) {
        t = 10;
    } else {
        t = min(10, 500 / N);
        if (t == 0) t = 1;
    }

    printf("%d\n", t);

    for (int i = 0; i < t; ++i) {
        vector<ll> a;
        int n;
        if (o == 1) {
            gen_spec(i + 1, a, n);
        } else if (o == 2) {
            gen_small(a, n);
        } else if (o == 3) {
            gen_down(N, a, n);
        } else if (o == 4) {
            gen_down_inc(N, a, n);
        } else if (o == 5) {
            gen_one(N, a, n);
        } else if (o == 6) {
            gen_sim_down(N, a, n);
        } else if (o == 7) {
            gen_rnd(N, a, n);
        } else {
            return 1;
        }
        print_case(a, n);
    }
    return 0;
}