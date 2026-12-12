#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    long long D;
    cin >> N >> D >> M;

    vector<int> species(N);
    vector<long long> weight(N);

    for (int i = 0; i < N; i++) {
        cin >> species[i] >> weight[i];
    }

    vector<int> freq(100001, 0);
    deque<int> mn, mx;

    int left = 0;
    int bestLen = 0, bestStart = 1;

    for (int right = 0; right < N; right++) {
        freq[species[right]]++;

        while (!mn.empty() && weight[mn.back()] >= weight[right])
            mn.pop_back();
        mn.push_back(right);

        while (!mx.empty() && weight[mx.back()] <= weight[right])
            mx.pop_back();
        mx.push_back(right);

        while (weight[mx.front()] - weight[mn.front()] > D ||
               freq[species[right]] > M) {

            freq[species[left]]--;

            if (mn.front() == left)
                mn.pop_front();

            if (mx.front() == left)
                mx.pop_front();

            left++;
        }

        int len = right - left + 1;

        if (len > bestLen) {
            bestLen = len;
            bestStart = left + 1;
        }
    }

    cout << bestLen << " " << bestStart << '\n';

    return 0;
}