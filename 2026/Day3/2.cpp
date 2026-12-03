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
    vector<pair<int, int>> trees;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                trees.push_back({i, j});
            }
        }
    }
    auto valid = [&](int x, int y) {
        return x >= 0 && x < n &&
               y >= 0 && y < m &&
               grid[x][y] == '#';
    };
    long long ans = 0;
    int k = trees.size();
    for (int i = 0; i < k; i++) {
        auto [x1, y1] = trees[i];
        for (int j = i + 1; j < k; j++) {
            auto [x2, y2] = trees[j];
            int dx = x2 - x1;
            int dy = y2 - y1;
            if (valid(x1 + dy, y1 - dx) && valid(x2 + dy, y2 - dx)) {
                ans++;
            }
            if (valid(x1 - dy, y1 + dx) && valid(x2 - dy, y2 + dx)) {
                ans++;
            }
        }
    }
    cout << ans / 4 << '\n';
    return 0;
}
// 2408
