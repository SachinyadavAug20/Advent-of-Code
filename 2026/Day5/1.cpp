#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll applyButton(ll x, string b) {
  if (b == "[bksp]") {
    return x / 10;
  }
  if (b == "[oct]") {
    if (x == 0)
      return 0;
    ll result = 0, place = 1;
    while (x > 0) {
      result += (x % 8) * place;
      x /= 8;
      place *= 10;
    }
    return result;
  }
  b = b.substr(1, b.size() - 2);
  if (b[0] == '*') {
    ll a = stoll(b.substr(1));
    return x * a;
  }
  if (b[0] == '/') {
    ll a = stoll(b.substr(1));
    return x / a;
  }
  size_t pos = b.find("->");
  if (pos != string::npos) {
    char from = b[0];
    char to = b[pos + 2];
    string s = to_string(x);
    for (char &c : s) {
      if (c == from)
        c = to;
    }
    return stoll(s);
  }
  ll a = stoll(b);
  if (x == 0) return a;
  return x * 10 + a;
}

int main() {
  string line;
  getline(cin, line);
  stringstream ss(line);
  vector<string> buttons;
  string b;
  while (ss >> b) {
    buttons.push_back(b);
  }
  set<ll> all = {0};
  set<ll> current = {0};
  for (int step = 1; step <= 3; step++) {
    set<ll> next;
    for (ll x : current) {
      for (string button : buttons) {
        ll y = applyButton(x, button);
        next.insert(y);
        all.insert(y);
      }
    }
    current = next;
  }
  ll ans = 0;
  for (ll x : all) {
    ans += x;
  }
  cout << ans << '\n';
  return 0;
}

// 23691
