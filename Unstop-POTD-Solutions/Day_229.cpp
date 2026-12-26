	#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Rider {
    ll x, v;
    int id;
};

struct Event {
    int i, j;
    ll num, den;
};

struct Query {
    int r, id;
    ll t;
};

vector<int> parent;

int findRoot(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<Rider> a(N);
    for (int i = 0; i < N; i++) {
        cin >> a[i].x >> a[i].v;
        a[i].id = i;
    }

    // Sort from front to back
    sort(a.begin(), a.end(), [](Rider p, Rider q) {
        return p.x > q.x;
    });

    vector<int> pos(N);
    for (int i = 0; i < N; i++)
        pos[a[i].id] = i;

    vector<int> st;
    vector<Event> events;
    vector<ll> num(N, 0), den(N, 0);

    // Find the first collision of each rider
    for (int i = 0; i < N; i++) {
        while (!st.empty()) {
            int j = st.back();

            if (a[i].v <= a[j].v) {
                st.pop_back();
                continue;
            }

            ll p = a[j].x - a[i].x;
            ll q = a[i].v - a[j].v;

            // Does j get held up before i reaches j?
            if (den[j] != 0 &&
                (__int128)p * den[j] >=
                (__int128)num[j] * q) {
                st.pop_back();
                continue;
            }

            num[i] = p;
            den[i] = q;
            events.push_back({i, j, p, q});
            break;
        }

        st.push_back(i);
    }

    // Riders who never get held up
    cout << N - (int)events.size() << '\n';

    // Sort collision events by exact time
    sort(events.begin(), events.end(),
         [](const Event& a, const Event& b) {
        return (__int128)a.num * b.den <
               (__int128)b.num * a.den;
    });

    vector<Query> queries(Q);
    for (int i = 0; i < Q; i++) {
        int r;
        ll t;
        cin >> r >> t;
        queries[i] = {pos[r - 1], i, t};
    }

    sort(queries.begin(), queries.end(),
         [](const Query& a, const Query& b) {
        return a.t < b.t;
    });

    parent.resize(N);
    iota(parent.begin(), parent.end(), 0);

    vector<pair<ll, ll>> ans(Q);
    int e = 0;

    for (auto query : queries) {
        // Apply all collisions at or before this minute
        while (e < (int)events.size() &&
               (__int128)events[e].num <=
               (__int128)query.t * events[e].den) {

            int u = findRoot(events[e].i);
            int v = findRoot(events[e].j);
            parent[u] = v;
            e++;
        }

        int leader = findRoot(query.r);

        ll speed = a[leader].v;
        ll distance = a[leader].x + speed * query.t;

        ans[query.id] = {speed, distance};
    }

    for (auto [speed, distance] : ans)
        cout << speed << " " << distance << '\n';

    return 0;
}