#include <bits/stdc++.h>
using namespace std;

bool check(const string& s, int k) {
    vector<char> pattern(k, '?');
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '?') continue;
        int pos = i % k;
        if (pattern[pos] == '?') {
            pattern[pos] = s[i];
        }
        else if (pattern[pos] != s[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    string s, line;
    while (getline(cin, line)) {
        s += line;
    } // big barcode add all codes
    int n = s.size();
    for (int k = 1; k <= n; k++) {
        if (check(s, k)) {
            cout << k << '\n';
            return 0;
        }
    }
    return 0;
}
// 1605
