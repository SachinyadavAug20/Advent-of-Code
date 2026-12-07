#include <bits/stdc++.h>
using namespace std;

int main() {
    unordered_map<int, vector<int>> adj;
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        size_t dash = line.find('-');
        if (dash == string::npos) continue;
        int u = stoi(line.substr(0, dash));
        stringstream ss(line.substr(dash + 1));
        string token;
        while (getline(ss, token, ',')) {
            int v = stoi(token);
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }
    int N = static_cast<int>(round(sqrt(adj.size())));
    int start_corner = -1;
    for (const auto& [u, neighbors] : adj) {
        if (neighbors.size() == 2) {
            start_corner = u;
            break;
        }
    }
    vector<vector<int>> grid(N, vector<int>(N, -1));
    unordered_set<int> visited;
    grid[0][0] = start_corner;
    visited.insert(start_corner);
    grid[0][1] = adj[start_corner][0];
    visited.insert(grid[0][1]);
    for (int c = 2; c < N; ++c) {
        int prev = grid[0][c - 1];
        for (int nxt : adj[prev]) {
            if (!visited.count(nxt) && adj[nxt].size() <= 3) {
                grid[0][c] = nxt;
                visited.insert(nxt);
                break;
            }
        }
    }
    for (int r = 1; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            int above = grid[r - 1][c];
            for (int nxt : adj[above]) {
                if (!visited.count(nxt)) {
                    grid[r][c] = nxt;
                    visited.insert(nxt);
                    break;
                }
            }
        }
    }
    cout << grid[N / 2][N / 2] << "\n";
    return 0;
}

// 29,39 <- noooo
// 43,53

