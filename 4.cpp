#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int minInstructions(const string& s) {
    int n = s.size();
    for (int p = 1; p < n; p++) {
        string seen(p, '?');
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            if (s[i] == '?')
                continue;
            char& c = seen[i % p];
            if (c == '?')
                c = s[i];
            else if (c != s[i])
                ok = false;
        }
        if (ok)
            return p;
    }
    return max(n, 1);
}

int main() {
    ifstream in("input.txt");
    string line;
    long long p1 = 0;
    string all;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        p1 += minInstructions(line);
        all += line;
    }
    cout << p1 << endl << minInstructions(all) << endl;
}
