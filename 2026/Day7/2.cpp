#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    unordered_map<string, int> id;
    auto getId = [&](const string& s) {
        return id.emplace(s, (int)id.size()).first->second;
    };
    struct Eq {
        vector<pair<int, double>> terms;
        double rx = 0, ry = 0;
    };
    vector<Eq> eqs;
    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        string a, isWord, type;
        if (!(iss >> a >> isWord >> type)) continue;

        Eq e;
        if (type == "at") {
            char comma;
            iss >> e.rx >> comma >> e.ry;
            e.terms = {{getId(a), 1.0}};
        } else if (type == "between") {
            string b, andWord, c;
            iss >> b >> andWord >> c;
            e.terms = {{getId(a), 2.0}, {getId(b), -1.0}, {getId(c), -1.0}};
        } else {
            string fromWord, b;
            iss >> fromWord >> b;
            char comma;
            istringstream(type) >> e.rx >> comma >> e.ry;
            e.terms = {{getId(a), 1.0}, {getId(b), -1.0}};
        }
        eqs.push_back(e);
    }
    int rows = eqs.size(), cols = id.size();
    vector<vector<double>> mat(rows, vector<double>(cols + 2, 0.0));
    for (int r = 0; r < rows; ++r) {
        for (auto [c, v] : eqs[r].terms) mat[r][c] += v;
        mat[r][cols] = eqs[r].rx;
        mat[r][cols + 1] = eqs[r].ry;
    }
    int pivotRow = 0;
    for (int col = 0; col < cols && pivotRow < rows; ++col) {
        int sel = pivotRow;
        for (int r = pivotRow + 1; r < rows; ++r)
            if (fabs(mat[r][col]) > fabs(mat[sel][col])) sel = r;
        if (fabs(mat[sel][col]) < 1e-9) continue;

        swap(mat[pivotRow], mat[sel]);
        double inv = 1.0 / mat[pivotRow][col];
        for (int c = col; c < cols + 2; ++c) mat[pivotRow][c] *= inv;

        for (int r = 0; r < rows; ++r) {
            double f = mat[r][col];
            if (r == pivotRow || fabs(f) < 1e-12) continue;
            for (int c = col; c < cols + 2; ++c) mat[r][c] -= f * mat[pivotRow][c];
        }
        pivotRow++;
    }
    int target = id["X"];
    for (int r = 0; r < pivotRow; ++r) {
        if (fabs(mat[r][target] - 1.0) > 1e-6) continue;
        bool solo = true;
        for (int c = 0; c < cols; ++c)
            if (c != target && fabs(mat[r][c]) > 1e-6) solo = false;
        if (solo) {
            cout << llround(mat[r][cols]) << "," << llround(mat[r][cols + 1]) << "\n";
            break;
        }
    }
}

// 12061,19288  -> WA
// 17132,18989
