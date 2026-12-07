#include <bits/stdc++.h>
using namespace std;

struct Rule {
    string type; // "at", "offset", or "between"
    long long x, y;
    string a, b;
};

unordered_map<string, Rule> rules;
unordered_map<string, pair<long long, long long>> memo;

pair<long long, long long> findPos(string name) {
    if (memo.count(name)) return memo[name];
    Rule r = rules[name];
    pair<long long, long long> ans;
    if (r.type == "at") {
        ans = {r.x, r.y};
    } else if (r.type == "offset") {
        auto p = findPos(r.a);
        ans = {p.first + r.x, p.second + r.y};
    } else {
        auto p1 = findPos(r.a);
        auto p2 = findPos(r.b);
        ans = {(p1.first + p2.first) / 2, (p1.second + p2.second) / 2};
    }
    return memo[name] = ans;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name, is, kind;
        ss >> name >> is >> kind;
        Rule r;
        if (kind == "at") {
            string coords;
            ss >> coords;
            r.type = "at";
            sscanf(coords.c_str(), "%lld,%lld", &r.x, &r.y);
        } else if (kind == "between") {
            string a, andWord, b;
            ss >> a >> andWord >> b;
            r.type = "between";
            r.a = a;
            r.b = b;
        } else {
            string fromWord, a;
            ss >> fromWord >> a;
            r.type = "offset";
            sscanf(kind.c_str(), "%lld,%lld", &r.x, &r.y);
            r.a = a;
        }
        rules[name] = r;
    }
    auto shovel = findPos("SHOVEL");
    cout << shovel.first << "," << shovel.second << "\n";
    return 0;
}

// 12663,19080
