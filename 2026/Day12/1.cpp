#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

using ll = long long;
const ll INF = 4e18;

// 0 = N, 1 = S, 2 = W, 3 = E
enum Side { N = 0, S = 1, W = 2, E = 3 };

using Port = pair<int, ll>;
using PortGraph = map<Port, map<Port, ll>>;

struct Room {
  vector<string> rec;
  vector<string> mun;
};

map<char, Room> parse_input(istream &in) {
  map<char, Room> rooms;
  string line;
  while (getline(in, line)) {
    if (line.rfind("Room \"", 0) == 0) {
      char name = line[6];
      Room r;
      // Skip blank lines before recursive grid
      while (getline(in, line) && line.empty())
        ;
      do {
        r.rec.push_back(line);
      } while (getline(in, line) && !line.empty());
      // Skip blank lines before mundane grid
      while (getline(in, line) && line.empty())
        ;
      do {
        r.mun.push_back(line);
      } while (getline(in, line) && !line.empty());
      rooms[name] = r;
    }
  }
  return rooms;
}

PortGraph solve_mundane(const vector<string> &grid) {
  int H = grid.size(), W_len = grid[0].size();
  map<pair<int, int>, Port> ports;
  for (int c = 0; c < W_len; ++c) {
    if (grid[0][c] == '.')
      ports[{0, c}] = {N, c};
    if (grid[H - 1][c] == '.')
      ports[{H - 1, c}] = {S, c};
  }
  for (int r = 0; r < H; ++r) {
    if (grid[r][0] == '.')
      ports[{r, 0}] = {W, r};
    if (grid[r][W_len - 1] == '.')
      ports[{r, W_len - 1}] = {E, r};
  }
  PortGraph res;
  int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
  for (auto &[start_rc, start_port] : ports) {
    vector<vector<int>> dist(H, vector<int>(W_len, -1));
    queue<pair<int, int>> q;
    dist[start_rc.first][start_rc.second] = 0;
    q.push(start_rc);
    while (!q.empty()) {
      auto [r, c] = q.front();
      q.pop();
      if (ports.count({r, c}) && make_pair(r, c) != start_rc) {
        res[start_port][ports[{r, c}]] = dist[r][c];
      }
      for (int i = 0; i < 4; ++i) {
        int nr = r + dr[i], nc = c + dc[i];
        if (nr >= 0 && nr < H && nc >= 0 && nc < W_len && grid[nr][nc] == '.' &&
            dist[nr][nc] == -1) {
          dist[nr][nc] = dist[r][c] + 1;
          q.push({nr, nc});
        }
      }
    }
  }
  return res;
}

map<char, PortGraph> expand_level(const map<char, Room> &rooms,
                                  const map<char, PortGraph> &prev,
                                  ll prev_size) {
  map<char, PortGraph> next_level;
  for (auto &[name, room] : rooms) {
    int K = room.rec.size();
    map<tuple<int, int, int, ll>, int> id_map;
    int num_nodes = 0;
    for (int r = 0; r < K; ++r) {
      for (int c = 0; c < K; ++c) {
        for (auto &[p, _] : prev.at(room.rec[r][c])) {
          id_map[{r, c, p.first, p.second}] = num_nodes++;
        }
      }
    }

    vector<vector<pair<int, ll>>> adj(num_nodes);
    for (int r = 0; r < K; ++r) {
      for (int c = 0; c < K; ++c) {
        const auto &sub = prev.at(room.rec[r][c]);
        for (auto &[p1, targets] : sub) {
          int u = id_map[{r, c, p1.first, p1.second}];
          for (auto &[p2, w] : targets) {
            int v = id_map[{r, c, p2.first, p2.second}];
            adj[u].push_back({v, w});
          }
          if (p1.first == E && c + 1 < K) {
            auto it = id_map.find({r, c + 1, W, p1.second});
            if (it != id_map.end()) {
              adj[u].push_back({it->second, 1});
              adj[it->second].push_back({u, 1});
            }
          }
          if (p1.first == S && r + 1 < K) {
            auto it = id_map.find({r + 1, c, N, p1.second});
            if (it != id_map.end()) {
              adj[u].push_back({it->second, 1});
              adj[it->second].push_back({u, 1});
            }
          }
        }
      }
    }
    vector<pair<int, Port>> outer;
    for (int i = 0; i < K; ++i) {
      for (auto &[p, _] : prev.at(room.rec[0][i]))
        if (p.first == N)
          outer.push_back(
              {id_map[{0, i, N, p.second}], {N, i * prev_size + p.second}});
      for (auto &[p, _] : prev.at(room.rec[K - 1][i]))
        if (p.first == S)
          outer.push_back(
              {id_map[{K - 1, i, S, p.second}], {S, i * prev_size + p.second}});
      for (auto &[p, _] : prev.at(room.rec[i][0]))
        if (p.first == W)
          outer.push_back(
              {id_map[{i, 0, W, p.second}], {W, i * prev_size + p.second}});
      for (auto &[p, _] : prev.at(room.rec[i][K - 1]))
        if (p.first == E)
          outer.push_back(
              {id_map[{i, K - 1, E, p.second}], {E, i * prev_size + p.second}});
    }
    PortGraph room_graph;
    for (auto &[start_id, start_port] : outer) {
      vector<ll> dist(num_nodes, INF);
      priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
      dist[start_id] = 0;
      pq.push({0, start_id});
      while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u])
          continue;
        for (auto [v, w] : adj[u]) {
          if (d + w < dist[v]) {
            dist[v] = d + w;
            pq.push({dist[v], v});
          }
        }
      }
      for (auto &[end_id, end_port] : outer) {
        if (end_id != start_id && dist[end_id] < INF) {
          room_graph[start_port][end_port] = dist[end_id];
        }
      }
    }
    next_level[name] = move(room_graph);
  }
  return next_level;
}

ll solve(const map<char, Room> &rooms, int expansions) {
  ll K = rooms.begin()->second.rec.size();
  ll size = rooms.begin()->second.mun.size();
  map<char, PortGraph> dists;
  for (auto &[name, room] : rooms) {
    dists[name] = solve_mundane(room.mun);
  }
  for (int step = 0; step <= expansions; ++step) {
    dists = expand_level(rooms, dists, size);
    size *= K;
  }
  ll ans = INF;
  for (auto &[p1, targets] : dists['T']) {
    if (p1.first != W)
      continue;
    for (auto &[p2, d] : targets) {
      if (p2.first == E)
        ans = min(ans, d);
    }
  }
  return ans;
}

int main() {
  ifstream fin("input.txt");
  if (!fin) {
    cerr << "Could not open input.txt\n";
    return 1;
  }
  auto rooms = parse_input(fin);
  cout << "0 expansions: " << solve(rooms, 0) << "\n";
  cout << "8 expansions: " << solve(rooms, 8) << "\n";
  return 0;
}

// 905961868637174
