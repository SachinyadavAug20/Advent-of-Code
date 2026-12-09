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

const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};
const int DIR_BIT[4] = {UP, DOWN, LEFT, RIGHT};
const int OPP_BIT[4] = {DOWN, UP, RIGHT, LEFT};

int shape_index(char c) {
    for (int i = 0; i < 6; ++i) {
        if (SHAPES[i].ch == c) return i;
    }
    return -1;
}

int main() {
    vector<string> grid;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) grid.push_back(line);
    }
    if (grid.empty()) return 0;
    int R = static_cast<int>(grid.size());
    int C = static_cast<int>(grid[0].size());
    vector<vector<int>> poss(R, vector<int>(C, 0));
    vector<vector<bool>> in_queue(R, vector<bool>(C, false));
    queue<pair<int, int>> q;
    auto enqueue = [&](int r, int c) {
        if (!in_queue[r][c]) {
            in_queue[r][c] = true;
            q.push({r, c});
        }
    };
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            char ch = grid[r][c];
            if (ch == '#') {
                poss[r][c] = 0;
            } else if (ch == '.') {
                poss[r][c] = (1 << 6) - 1;
            } else {
                int idx = shape_index(ch);
                poss[r][c] = (idx != -1) ? (1 << idx) : 0;
            }
            if (poss[r][c] != 0) {
                for (int d = 0; d < 4; ++d) {
                    int nr = r + DR[d];
                    int nc = c + DC[d];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) {
                        for (int s = 0; s < 6; ++s) {
                            if (SHAPES[s].dirs & DIR_BIT[d]) {
                                poss[r][c] &= ~(1 << s);
                            }
                        }
                    }
                }
            }
            enqueue(r, c);
        }
    }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        in_queue[r][c] = false;
        int mask = poss[r][c];
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d];
            int nc = c + DC[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] == '#') continue;
            bool can_connect = false;
            bool can_disconnect = (mask == 0);  // '#' never connects
            for (int s = 0; s < 6; ++s) {
                if (mask & (1 << s)) {
                    if (SHAPES[s].dirs & DIR_BIT[d]) {
                        can_connect = true;
                    } else {
                        can_disconnect = true;
                    }
                }
            }
            int nmask = poss[nr][nc];
            if (can_connect && !can_disconnect) {
                for (int s = 0; s < 6; ++s) {
                    if (!(SHAPES[s].dirs & OPP_BIT[d])) {
                        nmask &= ~(1 << s);
                    }
                }
            } else if (!can_connect && can_disconnect) {
                for (int s = 0; s < 6; ++s) {
                    if (SHAPES[s].dirs & OPP_BIT[d]) {
                        nmask &= ~(1 << s);
                    }
                }
            }
            if (nmask != poss[nr][nc]) {
                poss[nr][nc] = nmask;
                enqueue(nr, nc);
            }
        }
    }
    long long total_time = 0;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            int mask = poss[r][c];
            if (mask != 0 && (mask & (mask - 1)) == 0) {
                int s = __builtin_ctz(mask);
                long long pos_factor = 1LL + r + 1000LL * c;
                total_time += SHAPES[s].base_time * pos_factor;
            }
        }
    }
    cout << total_time << "\n";
    return 0;
}

// 8151236441
