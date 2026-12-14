#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using P = pair<ll, int>;

class Solution {
    int n;
    vector<vector<pair<int, int>>> adj;
    vector<vector<pair<int, ll>>> paths;
    vector<int> sz, parent;
    vector<bool> removed, active;

    vector<priority_queue<P, vector<P>, greater<P>>> pq;

    void getCentroid(int entry, int &centroid) {
        vector<int> nodes, st;
        st.push_back(entry);
        parent[entry] = -1;

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            nodes.push_back(u);

            for (auto [v, w] : adj[u]) {
                if (removed[v] || v == parent[u])
                    continue;

                parent[v] = u;
                st.push_back(v);
            }
        }

        int total = nodes.size();
        int best = total + 1;

        for (int i = (int)nodes.size() - 1; i >= 0; i--) {
            int u = nodes[i];
            sz[u] = 1;
            int mx = 0;

            for (auto [v, w] : adj[u]) {
                if (removed[v] || parent[v] != u)
                    continue;

                sz[u] += sz[v];
                mx = max(mx, sz[v]);
            }

            mx = max(mx, total - sz[u]);

            if (mx < best) {
                best = mx;
                centroid = u;
            }
        }
    }

    void addPaths(int centroid) {
        vector<tuple<int, int, ll>> st;
        st.push_back({centroid, -1, 0});

        while (!st.empty()) {
            auto [u, p, d] = st.back();
            st.pop_back();

            paths[u].push_back({centroid, d});

            for (auto [v, w] : adj[u]) {
                if (removed[v] || v == p)
                    continue;

                st.push_back({v, u, d + w});
            }
        }
    }

    void decompose(int entry) {
        int centroid = -1;
        getCentroid(entry, centroid);

        addPaths(centroid);
        removed[centroid] = true;

        for (auto [v, w] : adj[centroid]) {
            if (!removed[v])
                decompose(v);
        }
    }

    void toggle(int v) {
        active[v] = !active[v];

        if (active[v]) {
            for (auto [c, d] : paths[v]) {
                pq[c].push({d, v});
            }
        }
    }

    P query(int v) {
        P ans = {LLONG_MAX, INT_MAX};

        for (auto [c, d] : paths[v]) {
            while (!pq[c].empty() &&
                   !active[pq[c].top().second]) {
                pq[c].pop();
            }

            if (!pq[c].empty()) {
                auto [dist, node] = pq[c].top();

                ans = min(ans, {dist + d, node});
            }
        }

        return ans;
    }

public:
    void solve() {
        int Q;
        cin >> n >> Q;

        string s;
        cin >> s;

        adj.resize(n + 1);
        paths.resize(n + 1);
        sz.resize(n + 1);
        parent.resize(n + 1);
        removed.assign(n + 1, false);
        active.assign(n + 1, false);
        pq.resize(n + 1);

        int activeCount = 0;

        for (int i = 1; i <= n; i++) {
            active[i] = (s[i - 1] == '1');

            if (active[i])
                activeCount++;
        }

        for (int i = 0; i < n - 1; i++) {
            int u, v, w;
            cin >> u >> v >> w;

            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        decompose(1);

        for (int i = 1; i <= n; i++) {
            if (active[i]) {
                for (auto [c, d] : paths[i]) {
                    pq[c].push({d, i});
                }
            }
        }

        while (Q--) {
            char type;
            int v;
            cin >> type >> v;

            if (type == 'T') {
                toggle(v);
                activeCount += active[v] ? 1 : -1;
            }
            else {
                P ans = query(v);

                if (ans.first == LLONG_MAX)
                    cout << "NONE\n";
                else
                    cout << ans.second << " " << ans.first << "\n";
            }
        }

        cout << "ACTIVE " << activeCount << "\n";
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Solution sol;
    sol.solve();

    return 0;
}