#include <bits/stdc++.h>
using namespace std;

// obs
// re-arrage/re-order colors

int main() {
    string s;
    cin >> s;
    string colors = "roygbv";
    int freq[6] = {};
    for (char c : s) {
        freq[colors.find(c)]++;
    }
    int current = 0;
    long long total = 0;
    for (int step = 0; step < s.size(); step++) {
        int bestDist = -1;
        int bestColor = -1;
        for (int i = 0; i < 6; i++) { // max distance chooose
            if (freq[i] == 0) continue;
            int dist = (i - current + 5) % 6 + 1;
            if (dist > bestDist) {
                bestDist = dist;
                bestColor = i;
            }
        }
        total += bestDist;
        freq[bestColor]--;
        current = bestColor;
    }
    cout << total << '\n';
    return 0;
}
// 6445
