#include <bits/stdc++.h>
using namespace std;

int main() {
    unordered_map<long long, int> freq;
    long long x;
    while (cin >> x) {
        freq[x]++;
    }
    vector<pair<int, long long>> v;
    for (auto &p : freq) {
        v.push_back({p.second, p.first});
    }
    sort(v.rbegin(), v.rend()); // reverse begin reverse end
    long long ans = 1;
    for (int i = 0; i < 3; i++) {
        ans *= v[i].second;
    }
    cout << ans << '\n';
    return 0;
}
// 71020800
