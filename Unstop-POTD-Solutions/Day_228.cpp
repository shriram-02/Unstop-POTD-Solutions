#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <set>
#include <iterator>
using namespace std;

static int par[200005], sz[200005], heavyChild[200005], headNode[200005], tin[200005], nxt[200005], at[200005];
static long long w[200005], d[200005];

int lca(int u, int v) {
    while (headNode[u] != headNode[v]) {
        if (tin[headNode[u]] > tin[headNode[v]]) u = par[headNode[u]];
        else v = par[headNode[v]];
    }
    return tin[u] < tin[v] ? u : v;
}

long long dist(int u, int v) {
    return d[u] + d[v] - 2 * d[lca(u, v)];
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 2; i <= n; i++) scanf("%d %lld", &par[i], &w[i]);
    for (int i = n; i >= 1; i--) {
        sz[i]++;
        if (i > 1) {
            int p = par[i];
            sz[p] += sz[i];
            if (!heavyChild[p] || sz[i] > sz[heavyChild[p]]) heavyChild[p] = i;
        }
    }
    headNode[1] = 1;
    tin[1] = 0;
    nxt[1] = 1;
    at[0] = 1;
    for (int i = 2; i <= n; i++) {
        int p = par[i];
        d[i] = d[p] + w[i];
        headNode[i] = heavyChild[p] == i ? headNode[p] : i;
        tin[i] = nxt[p];
        nxt[p] += sz[i];
        nxt[i] = tin[i] + 1;
        at[tin[i]] = i;
    }
    int q;
    scanf("%d", &q);
    set<int> s;
    long long total = 0;
    while (q--) {
        int x;
        scanf("%d", &x);
        int t = tin[x];
        auto it = s.find(t);
        bool removing = it != s.end();
        if (removing) s.erase(it);
        if (!s.empty()) {
            auto nx = s.lower_bound(t);
            auto pv = nx == s.begin() ? prev(s.end()) : prev(nx);
            if (nx == s.end()) nx = s.begin();
            int a = at[*pv], b = at[*nx];
            long long delta = dist(a, x) + dist(x, b) - dist(a, b);
            total += removing ? -delta : delta;
        }
        if (!removing) s.insert(t);
        printf("%lld\n", total / 2);
    }
    return 0;
}