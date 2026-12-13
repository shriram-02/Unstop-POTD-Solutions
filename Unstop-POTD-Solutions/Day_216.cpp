
#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int bit[N];

void update(int i, int val) {
    while (i < N) {
        bit[i] += val;
        i += i & -i;
    }
}

int query(int i) {
    int sum = 0;
    while (i > 0) {
        sum += bit[i];
        i -= i & -i;
    }
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    vector<int> pos[100001];
    int idx = 0, total = 0;

    while (Q--) {
        string op;
        int c;
        cin >> op >> c;

        if (op == "IN") {
            ++idx;
            pos[c].push_back(idx);
            update(idx, 1);
            total++;
        } 
        else {
            if (pos[c].empty()) {
                cout << "MISSING\n";
            } 
            else {
                int p = pos[c].back();
                pos[c].pop_back();

                int effort = total - query(p);

                cout << effort << '\n';

                update(p, -1);
                total--;
            }
        }
    }

    return 0;
}
