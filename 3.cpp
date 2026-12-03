#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ifstream in("input.txt");
    vector<string> g;
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (!line.empty())
            g.push_back(line);
    }

    int h = g.size();
    int w = h ? g[0].size() : 0;
    long long p1 = 0;
    for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++) {
            if (g[r][c] != '#')
                continue;
            for (int k = 1; r + k < h && c + k < w; k++)
                if (g[r][c + k] == '#' && g[r + k][c] == '#' && g[r + k][c + k] == '#')
                    p1++;
        }

    vector<pair<int, int>> t;
    for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++)
            if (g[r][c] == '#')
                t.push_back({r, c});

    auto tree = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w && g[r][c] == '#'; };

    long long p2 = 0;
    for (auto [r1, c1] : t)
        for (auto [r2, c2] : t) {
            if (r1 == r2 && c1 == c2)
                continue;
            int dr = r2 - r1, dc = c2 - c1;
            if (tree(r1 - dc, c1 + dr) && tree(r2 - dc, c2 + dr))
                p2++;
        }
    p2 /= 4;

    cout << p1 << "\n" << p2 << "\n";
    return 0;
}
