
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Fenwick {
    int n;
    vector<ll> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void update(int i, ll val) {
        while (i <= n) {
            bit[i] += val;
            i += i & -i;
        }
    }

    ll query(int i) {
        ll sum = 0;
        while (i > 0) {
            sum += bit[i];
            i -= i & -i;
        }
        return sum;
    }

    ll rangeQuery(int l, int r) {
        return query(r) - query(l - 1);
    }
};

struct Node {
    ll value;
    int id;
};

Node mergeNode(Node a, Node b) {
    if (a.value != b.value)
        return a.value > b.value ? a : b;

    return a.id < b.id ? a : b;
}

struct SegmentTree {
    int n;
    vector<Node> tree;

    SegmentTree(int n) : n(n) {
        tree.resize(4 * n + 4, {-1, INT_MAX});
    }

    void update(int idx, Node val, int node, int l, int r) {
        if (l == r) {
            tree[node] = val;
            return;
        }

        int mid = (l + r) / 2;

        if (idx <= mid)
            update(idx, val, node * 2, l, mid);
        else
            update(idx, val, node * 2 + 1, mid + 1, r);

        tree[node] = mergeNode(
            tree[node * 2],
            tree[node * 2 + 1]
        );
    }

    void update(int idx, Node val) {
        update(idx, val, 1, 1, n);
    }

    Node query(int ql, int qr, int node, int l, int r) {
        if (qr < l || r < ql)
            return {-1, INT_MAX};

        if (ql <= l && r <= qr)
            return tree[node];

        int mid = (l + r) / 2;

        return mergeNode(
            query(ql, qr, node * 2, l, mid),
            query(ql, qr, node * 2 + 1, mid + 1, r)
        );
    }

    Node query(int l, int r) {
        return query(l, r, 1, 1, n);
    }
};

struct Query {
    int l, r, d, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> val(n + 1);
    vector<vector<int>> adj(n + 1);

    cin >> val[1];

    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p >> val[i];
        adj[p].push_back(i);
    }

    vector<int> tin(n + 1), tout(n + 1);
    vector<int> depth(n + 1);

    // Iterative DFS
    int timer = 0;
    stack<pair<int, int>> st;

    st.push({1, 0});

    while (!st.empty()) {
        int u = st.top().first;
        int &state = st.top().second;

        if (state == 0)
            tin[u] = ++timer;

        if (state < (int)adj[u].size()) {
            int v = adj[u][state++];
            depth[v] = depth[u] + 1;
            st.push({v, 0});
        } else {
            tout[u] = timer;
            st.pop();
        }
    }

    vector<int> order(n);
    iota(order.begin(), order.end(), 1);

    sort(order.begin(), order.end(), [&](int a, int b) {
        return depth[a] < depth[b];
    });

    int q;
    cin >> q;

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        int v, r;
        cin >> v >> r;

        queries[i] = {
            tin[v],
            tout[v],
            depth[v] + r,
            i
        };
    }

    sort(queries.begin(), queries.end(), [](const Query &a, const Query &b) {
        return a.d < b.d;
    });

    Fenwick countBIT(n), sumBIT(n);
    SegmentTree seg(n);

    vector<ll> ansCount(q), ansSum(q);
    vector<int> ansMax(q);

    int j = 0;

    for (const auto &qu : queries) {

        while (j < n && depth[order[j]] <= qu.d) {
            int u = order[j++];

            countBIT.update(tin[u], 1);
            sumBIT.update(tin[u], val[u]);

            seg.update(tin[u], {val[u], u});
        }

        ansCount[qu.id] =
            countBIT.rangeQuery(qu.l, qu.r);

        ansSum[qu.id] =
            sumBIT.rangeQuery(qu.l, qu.r);

        ansMax[qu.id] =
            seg.query(qu.l, qu.r).id;
    }

    for (int i = 0; i < q; i++) {
        cout << "buoys=" << ansCount[i]
             << " total=" << ansSum[i]
             << " heaviest=" << ansMax[i] << '\n';
    }

    return 0;
}
