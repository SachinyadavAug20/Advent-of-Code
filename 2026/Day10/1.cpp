#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

const long long INF = 1e15;

// hungarian algo 
long long hungarian(const vector<vector<long long>>& cost) {
    int n = static_cast<int>(cost.size());
    int m = static_cast<int>(cost[0].size());
    vector<long long> u(n + 1, 0), v(m + 1, 0);
    vector<int> p(m + 1, 0), way(m + 1, 0);
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<long long> minv(m + 1, INF);
        vector<bool> used(m + 1, false);
        do {
            used[j0] = true;
            int i0 = p[j0];
            long long delta = INF;
            int j1 = 0;
            for (int j = 1; j <= m; ++j) {
                if (!used[j]) {
                    long long cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }
            for (int j = 0; j <= m; ++j) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }
    return -v[0];
}

long long solve_region(const vector<string>& grid) {
    int R = static_cast<int>(grid.size());
    int C = static_cast<int>(grid[0].size());
    vector<pair<int, int>> robots, shelters;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == '@') robots.push_back({r, c});
            else if (grid[r][c] == 'S') shelters.push_back({r, c});
        }
    }
    int n = static_cast<int>(robots.size());
    int m = static_cast<int>(shelters.size());
    if (n == 0) return 0;
    vector<vector<long long>> cost(n, vector<long long>(m, INF));
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    for (int i = 0; i < n; ++i) {
        vector<vector<int>> dist(R, vector<int>(C, -1));
        queue<pair<int, int>> q;
        auto [sr, sc] = robots[i];
        dist[sr][sc] = 0;
        q.push({sr, sc});
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                    grid[nr][nc] != '#' && dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;
                    q.push({nr, nc});
                }
            }
        }
        for (int j = 0; j < m; ++j) {
            auto [tr, tc] = shelters[j];
            if (dist[tr][tc] != -1) {
                cost[i][j] = dist[tr][tc];
            }
        }
    }
    return hungarian(cost);
}

int main() {
    vector<vector<string>> regions;
    vector<string> current;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            if (!current.empty()) {
                regions.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(line);
        }
    }
    if (!current.empty()) {
        regions.push_back(current);
    }
    unsigned long long product = 1;
    for (const auto& grid : regions) {
        long long moves = solve_region(grid);
        product *= static_cast<unsigned long long>(moves);
    }
    cout << product << "\n";
    return 0;
}

// 34749388800
