#include <bits/stdc++.h>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <cstdint>

using namespace std;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

long long solve(const vector<string>& g) {
    int R = g.size(), C = g[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));
    queue<pair<int, int>> q;
    vector<int> start;

    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (g[r][c] == 'S') {
                dist[r][c] = 0;
                q.push({r, c});
            } else if (g[r][c] == '@') {
                start.push_back(r * C + c);
            }
        }
    }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc] != '#' && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    sort(start.begin(), start.end());
    auto h = [&](const vector<int>& s) {
        int res = 0;
        for (int p : s) res = max(res, dist[p / C][p % C]);
        return res;
    };
    using State = tuple<int, int, vector<int>>;
    priority_queue<State, vector<State>, greater<State>> pq;
    map<vector<int>, int> best;
    pq.push({h(start), 0, start});
    best[start] = 0;
    while (!pq.empty()) {
        auto [f, cost, s] = pq.top();
        pq.pop();
        if (cost > best[s]) continue;
        if (f == cost) return cost;
        for (int d = 0; d < 4; d++) {
            vector<int> nxt = s;
            sort(nxt.begin(), nxt.end(), [&](int a, int b) {
                return (a / C) * dr[d] + (a % C) * dc[d] > (b / C) * dr[d] + (b % C) * dc[d];
            });
            for (int& p : nxt) {
                int nr = p / C + dr[d], nc = p % C + dc[d];
                int np = nr * C + nc;
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc] != '#' &&
                    find(nxt.begin(), nxt.end(), np) == nxt.end()) {
                    p = np;
                }
            }
            sort(nxt.begin(), nxt.end());
            if (!best.count(nxt) || cost + 1 < best[nxt]) {
                best[nxt] = cost + 1;
                pq.push({cost + 1 + h(nxt), cost + 1, nxt});
            }
        }
    }
    return -1;
}

int main() {
    vector<vector<string>> regions;
    vector<string> cur;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) {
            if (!cur.empty()) {
                regions.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(line);
        }
    }
    if (!cur.empty()) regions.push_back(cur);
    unsigned long long ans = 1;
    for (const auto& g : regions) {
        ans *= solve(g);
    }
    cout << ans << "\n";
    return 0;
}

// 616917600
