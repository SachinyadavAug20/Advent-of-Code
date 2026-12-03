#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<string> grid;
    string s;
    while (cin >> s) {
        grid.push_back(s);
    }
    int n = grid.size();
    int m = grid[0].size();
    long long ans = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            if (grid[r][c] != '#') continue;
            for (int d = 1; r + d < n && c + d < m; d++) {
                if (grid[r][c + d] == '#' && grid[r + d][c] == '#' && grid[r + d][c + d] == '#') {
                    ans++;
                }
            }
        }
    }
    cout << ans << '\n';
    return 0;
} // O(n^2)
  // 390
