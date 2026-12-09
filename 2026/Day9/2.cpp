#include <bits/stdc++.h>
using namespace std;

constexpr int UP = 1 << 0;
constexpr int DOWN = 1 << 1;
constexpr int LEFT = 1 << 2;
constexpr int RIGHT = 1 << 3;

struct Shape {
    char ch;
    int dirs;
    long long base_time;
};

constexpr Shape SHAPES[6] = {
    {'|', UP | DOWN, 2},
    {'-', LEFT | RIGHT, 3},
    {'F', DOWN | RIGHT, 5},
    {'7', DOWN | LEFT, 7},
    {'L', UP | RIGHT, 11},
    {'J', UP | LEFT, 13},
};

constexpr int DR[4] = {-1, 1, 0, 0};
constexpr int DC[4] = {0, 0, -1, 1};
constexpr int DIR_BIT[4] = {UP, DOWN, LEFT, RIGHT};
constexpr int OPP_BIT[4] = {DOWN, UP, RIGHT, LEFT};

int R, C, N, total_traces;
vector<string> grid;

int shape_index(char c) {
    for (int i = 0; i < 6; ++i) {
        if (SHAPES[i].ch == c) return i;
    }
    return -1;
}

struct State {
    vector<uint8_t> poss;
    vector<uint8_t> confirmed;
    vector<int> other_end;
    vector<int> path_len;
};

bool propagate(State& st, queue<int>& q, vector<uint8_t>& in_q) {
    auto enqueue = [&](int u) {
        if (!in_q[u]) {
            in_q[u] = 1;
            q.push(u);
        }
    };
    auto forbid_edge = [&](int u, int v, int d) -> bool {
        uint8_t um = st.poss[u];
        uint8_t vm = st.poss[v];
        for (int s = 0; s < 6; ++s) {
            if (SHAPES[s].dirs & DIR_BIT[d]) um &= ~(1 << s);
            if (SHAPES[s].dirs & OPP_BIT[d]) vm &= ~(1 << s);
        }
        if (um == 0 || vm == 0) return false;
        if (um != st.poss[u]) {
            st.poss[u] = um;
            enqueue(u);
        }
        if (vm != st.poss[v]) {
            st.poss[v] = vm;
            enqueue(v);
        }
        return true;
    };
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        in_q[u] = 0;
        int r = u / C, c = u % C;
        uint8_t mask = st.poss[u];
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int v = nr * C + nc;
            if (grid[nr][nc] == '#') continue;
            bool can_conn = false;
            bool can_disc = (mask == 0);
            for (int s = 0; s < 6; ++s) {
                if (mask & (1 << s)) {
                    if (SHAPES[s].dirs & DIR_BIT[d]) can_conn = true;
                    else can_disc = true;
                }
            }
            uint8_t nmask = st.poss[v];
            if (can_conn && !can_disc) {
                for (int s = 0; s < 6; ++s) {
                    if (!(SHAPES[s].dirs & OPP_BIT[d])) nmask &= ~(1 << s);
                }
                if (nmask == 0) return false;
                if (nmask != st.poss[v]) {
                    st.poss[v] = nmask;
                    enqueue(v);
                }
                if (!(st.confirmed[u] & DIR_BIT[d])) {
                    st.confirmed[u] |= DIR_BIT[d];
                    st.confirmed[v] |= OPP_BIT[d];
                    if (st.other_end[u] == v) {
                        if (st.path_len[u] < total_traces) return false;
                    } else {
                        int a = st.other_end[u];
                        int b = st.other_end[v];
                        int L = st.path_len[u] + st.path_len[v];
                        st.other_end[a] = b;
                        st.other_end[b] = a;
                        st.path_len[a] = L;
                        st.path_len[b] = L;
                        if (L > 2 && L < total_traces) {
                            int ar = a / C, ac = a % C;
                            int br = b / C, bc = b % C;
                            if (abs(ar - br) + abs(ac - bc) == 1) {
                                int dir_ab = -1;
                                for (int k = 0; k < 4; ++k) {
                                    if (ar + DR[k] == br && ac + DC[k] == bc) {
                                        dir_ab = k;
                                        break;
                                    }
                                }
                                if (!forbid_edge(a, b, dir_ab)) return false;
                            }
                        }
                    }
                }
            } else if (!can_conn && can_disc) {
                for (int s = 0; s < 6; ++s) {
                    if (SHAPES[s].dirs & OPP_BIT[d]) nmask &= ~(1 << s);
                }
                if (nmask == 0) return false;
                if (nmask != st.poss[v]) {
                    st.poss[v] = nmask;
                    enqueue(v);
                }
            }
        }
    }
    return true;
}

bool solve(State& st) {
    int best = -1, best_cnt = 10;
    for (int u = 0; u < N; ++u) {
        if (st.poss[u] == 0) continue;
        int cnt = __builtin_popcount(st.poss[u]);
        if (cnt > 1 && cnt < best_cnt) {
            best_cnt = cnt;
            best = u;
            if (cnt == 2) break;
        }
    }
    if (best == -1) return true;
    uint8_t choices = st.poss[best];
    for (int s = 0; s < 6; ++s) {
        if (!(choices & (1 << s))) continue;
        State next_st = st;
        next_st.poss[best] = (1 << s);
        queue<int> q;
        vector<uint8_t> in_q(N, 0);
        q.push(best);
        in_q[best] = 1;
        if (propagate(next_st, q, in_q) && solve(next_st)) {
            st = std::move(next_st);
            return true;
        }
    }
    return false;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) grid.push_back(line);
    }
    if (grid.empty()) return 0;
    R = (int)grid.size();
    C = (int)grid[0].size();
    N = R * C;
    total_traces = 0;
    State st;
    st.poss.assign(N, 0);
    st.confirmed.assign(N, 0);
    st.other_end.resize(N);
    st.path_len.assign(N, 1);
    iota(st.other_end.begin(), st.other_end.end(), 0);
    queue<int> q;
    vector<uint8_t> in_q(N, 0);
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            int u = r * C + c;
            char ch = grid[r][c];
            if (ch == '#') {
                st.poss[u] = 0;
            } else {
                total_traces++;
                if (ch == '.') {
                    st.poss[u] = (1 << 6) - 1;
                } else {
                    int idx = shape_index(ch);
                    st.poss[u] = (idx != -1) ? (1 << idx) : 0;
                }
                for (int d = 0; d < 4; ++d) {
                    int nr = r + DR[d], nc = c + DC[d];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) {
                        for (int s = 0; s < 6; ++s) {
                            if (SHAPES[s].dirs & DIR_BIT[d]) {
                                st.poss[u] &= ~(1 << s);
                            }
                        }
                    }
                }
            }
            q.push(u);
            in_q[u] = 1;
        }
    }
    if (!propagate(st, q, in_q) || !solve(st)) {
        cerr << "No valid single-loop solution found.\n";
        return 1;
    }
    long long total_time = 0;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            uint8_t mask = st.poss[r * C + c];
            if (mask != 0) {
                int s = __builtin_ctz(mask);
                long long pos_factor = 1LL + r + 1000LL * c;
                total_time += SHAPES[s].base_time * pos_factor;
            }
        }
    }
    cout << total_time << "\n";
    return 0;
}

// 8828099725
