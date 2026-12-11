#include <bits/stdc++.h>
using namespace std;

int main() {
    long long acc = 2026;
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string a, eq, lhs, op, rhs;
        ss >> a >> eq >> lhs >> op >> rhs;
        string kw, cvar, cmp;
        long long y;
        bool run = true;
        if (ss >> kw >> cvar >> cmp >> y) {
            if (cmp == "<") run = (acc < y);
            else if (cmp == ">") run = (acc > y);
        }
        if (run) {
            if (op == "+") acc = acc + stoll(rhs);
            else acc = stoll(lhs) - acc;
        }
    }
    cout << acc << "\n";
    return 0;
}

// 7411264
