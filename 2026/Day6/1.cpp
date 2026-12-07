#include <bits/stdc++.h>
using namespace std;

map<int, vector<int>> adj;

int bfs(int src) {
    map<int, int> dist;
    queue<int> q;
    q.push(src);
    dist[src] = 0;
    int mx = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (!dist.count(v)) {
                dist[v] = dist[u] + 1;
                mx = max(mx, dist[v]);
                q.push(v);
            }
        }
    }
    return mx;
}

int main() {
    string s;
    while (getline(cin, s)) {
        if (s.empty()) continue;
        for (char &c : s) {
            if (c == '-' || c == ',')
                c = ' ';
        }
        stringstream ss(s);
        int u, v;
        ss >> u;
        while (ss >> v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }
    int ans = -1;
    int best = INT_MAX;
    for (auto &[node, neighbors] : adj) {
        int eccentricity = bfs(node);
        if (eccentricity < best) {
            best = eccentricity;
            ans = node;
        }
    }
    cout << ans << '\n';
    return 0;
}

// 1591
