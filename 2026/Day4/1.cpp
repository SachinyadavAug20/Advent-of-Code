#include <bits/stdc++.h>
using namespace std;

int solve(string s) {
    int n = s.size();

    for (int k = 1; k <= n; k++) {
        vector<char> pattern(k, '?');
        bool valid = true;

        for (int i = 0; i < n; i++) {
            int pos = i % k;
            if (s[i] == '?') continue;
            if (pattern[pos] == '?') {
                pattern[pos] = s[i];
            }
            else if (pattern[pos] != s[i]) {
                valid = false;
                break;
            }
        }
        if (valid) return k;
    }
    return n;
}
int main() {
    string s;
    long long ans = 0;
    while (cin >> s) {
        ans += solve(s);
    }
    cout << ans << '\n';
    return 0;
} // O(n^2)
  
// 6110 <- too low
// 8029  W
