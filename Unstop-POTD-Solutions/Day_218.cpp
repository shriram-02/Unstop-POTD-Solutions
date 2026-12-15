#include <bits/stdc++.h>
using namespace std;

struct Batch {
    long long expiry, units;

    bool operator>(const Batch& other) const {
        return expiry > other.expiry;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int E;
    cin >> E;

    const int MAXD = 100000;

    vector<priority_queue<Batch, vector<Batch>, greater<Batch>>> stock(MAXD + 1);

    long long waste = 0;
    vector<string> ans;

    int finalDay = 0;

    for (int i = 0; i < E; i++) {
        char type;
        int day, drug;
        long long units;

        cin >> type >> day >> drug >> units;
        finalDay = day;

        if (type == 'R') {
            long long expiry;
            cin >> expiry;

            stock[drug].push({expiry, units});
        }
        else {
            long long needed = units;
            int batches = 0;

            auto &pq = stock[drug];

            while (!pq.empty() && pq.top().expiry < day) {
                waste += pq.top().units;
                pq.pop();
            }

            while (needed > 0 && !pq.empty()) {
                Batch b = pq.top();
                pq.pop();

                batches++;

                long long taken = min(needed, b.units);
                needed -= taken;
                b.units -= taken;

                if (b.units > 0) {
                    pq.push(b);
                    break;
                }
            }

            if (needed == 0) {
                ans.push_back("FULL " + to_string(batches));
            }
            else {
                ans.push_back("SHORT " + to_string(needed));
            }
        }
    }

    for (auto &pq : stock) {
        while (!pq.empty()) {
            Batch b = pq.top();
            pq.pop();

            if (b.expiry < finalDay) {
                waste += b.units;
            }
        }
    }

    for (const string &s : ans) {
        cout << s << '\n';
    }

    cout << "WASTE " << waste << '\n';

    return 0;
}