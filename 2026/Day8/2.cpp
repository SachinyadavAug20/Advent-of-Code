#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using i128 = __int128_t;

string parse_last_token(const string& line) {
    stringstream ss(line);
    string tok, last;
    while (ss >> tok) last = tok;
    return last;
}

bool next_nonempty_line(istream& in, string& out) {
    while (getline(in, out)) {
        if (out.find_first_not_of(" \t\r\n") != string::npos) return true;
    }
    return false;
}

int main() {
    string line1, line2, line3;
    if (!next_nonempty_line(cin, line1) ||
        !next_nonempty_line(cin, line2) ||
        !next_nonempty_line(cin, line3)) {
        return 0;
    }
    string seed = parse_last_token(line1);
    i64 start = stoll(parse_last_token(line2)) + 100000000000000LL;
    i64 length = stoll(parse_last_token(line3));
    i64 L0 = static_cast<i64>(seed.size());
    string ans;
    ans.reserve(length);
    for (i64 pos = start; pos < start + length; ++pos) {
        i64 p = pos;
        while (p > L0) {
            i64 diff = p - L0;
            i64 N = static_cast<i64>(sqrtl(2.0L * diff));
            while ((i128)N * (N + 1) / 2 < diff) ++N;
            while ((i128)(N - 1) * N / 2 >= diff) --N;
            i64 L_prev = L0 + static_cast<i64>((i128)(N - 1) * N / 2);
            i64 k = p - L_prev - 1;
            p = (2 * N - 1) - k;
        }
        ans.push_back(seed[p - 1]);
    }
    cout << ans << '\n';
    return 0;
}

// ffckrjcwdrnrjcwd
