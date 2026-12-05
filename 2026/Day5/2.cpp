#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int LIMIT = 9999;

ll applyButton(ll x, const string &button) {
  ll result = x;
  if (button == "[bksp]") {
    result = x / 10;
  } else if (button == "[oct]") {
    if (x == 0) {
      result = 0;
    } else {
      ll temp = x;
      ll place = 1;
      result = 0;

      while (temp > 0) {
        result += (temp % 8) * place;
        temp /= 8;
        place *= 10;
      }
    }
  } else {
    string b = button.substr(1, button.size() - 2);
    if (b[0] == '*') {
      ll a = stoll(b.substr(1));
      if (a != 0 && x > LIMIT / a) {
        return x;
      }
      result = x * a;
    } else if (b[0] == '/') {
      ll a = stoll(b.substr(1));
      result = x / a;
    } else {
      size_t pos = b.find("->");
      if (pos != string::npos) {
        char from = b[0];
        char to = b[pos + 2];
        string s = to_string(x);
        for (char &c : s) {
          if (c == from) {
            c = to;
          }
        }
        result = stoll(s);
      } else {
        ll a = stoll(b);
        if (x == 0) {
          result = a;
        } else {
          result = x * 10 + a;
        }
      }
    }
  }
  if (result > LIMIT) {
    return x;
  }
  return result;
}

ll solve(vector<string> &buttons) {
  vector<bool> visited(10000, false);
  queue<int> q;
  visited[0] = true;
  q.push(0);
  ll ans = 0;
  while (!q.empty()) {
    int x = q.front();
    q.pop();
    ans += x;
    for (const string &button : buttons) {
      int y = applyButton(x, button);
      if (!visited[y]) {
        visited[y] = true;
        q.push(y);
      }
    }
  }

  return ans;
}

int main() {
  string line;
  while (getline(cin, line)) {
    if (line.empty())
      continue;
    stringstream ss(line);
    vector<string> buttons;
    string button;
    while (ss >> button) {
      buttons.push_back(button);
    }
    cout << solve(buttons) << '\n';
  }
  return 0;
}

// 41317490
