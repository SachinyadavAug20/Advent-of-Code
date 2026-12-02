#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string colors = "roygbv";
    int current = 0;
    long long total = 0;
    for (char ch : s) {
        int next = colors.find(ch);
        int dist = (next - current + 5) % 6 + 1;
        total += dist;
        current = next;
    }
    cout << total << '\n';
    return 0;
}
// 3960
