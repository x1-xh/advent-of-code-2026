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

    cout << p1 << "\n";
    return 0;
}
