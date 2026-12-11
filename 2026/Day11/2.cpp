#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    vector<tuple<bool, ll, char, ll>> ops;
    string s, a, b, op, c, kw, cv, cmp;
    ll y = 0;
    while (getline(cin, s)) {
        if (s.empty()) continue;
        stringstream ss(s);
        ss >> a >> b >> a >> op >> c;
        char ch = 0;
        if (ss >> kw >> cv >> cmp >> y) ch = cmp[0];
        ops.push_back({op == "+", stoll(op == "+" ? c : a), ch, y});
    }
    vector<pair<ll, ll>> cur = {{2026, 2026}};
    reverse(ops.begin(), ops.end());
    for (auto [add, x, ch, y] : ops) {
        vector<pair<ll, ll>> nxt;
        auto push = [&](ll l, ll r) { if (l <= r) nxt.push_back({l, r}); };
        for (auto [l, r] : cur) {
            ll tl = add ? l - x : x - r;
            ll tr = add ? r - x : x - l;
            if (!ch) push(tl, tr);
            else if (ch == '<') push(max(l, y), r), push(tl, min(tr, y - 1));
            else push(l, min(r, y)), push(max(tl, y + 1), tr);
        }
        sort(nxt.begin(), nxt.end());
        cur.clear();
        for (auto [l, r] : nxt) {
            if (!cur.empty() && l <= cur.back().second + 1)
                cur.back().second = max(cur.back().second, r);
            else cur.push_back({l, r});
        }
    }
    ll ans = 0;
    for (auto [l, r] : cur) ans += r - l + 1;
    cout << ans << "\n";
}

// 150079585754576
