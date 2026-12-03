#include <array>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

const string ORDER = "roygbv";

int dist(int from, int to) {
    int d = ((to - from) % 6 + 6) % 6;
    return d == 0 ? 6 : d;
}

int main() {
    ifstream in("input.txt");
    string prog;
    in >> prog;

    long long p1 = 0;
    int pos = 0;
    for (char c : prog) {
        int t = ORDER.find(c);
        p1 += dist(pos, t);
        pos = t;
    }

    array<int, 6> cnt{};
    for (char c : prog)
        cnt[ORDER.find(c)]++;
    long long p2 = 0;
    pos = 0;
    for (size_t i = 0; i < prog.size(); i++) {
        int best = -1;
        for (int t = 0; t < 6; t++)
            if (cnt[t] && (best == -1 || dist(pos, t) > dist(pos, best)))
                best = t;
        p2 += dist(pos, best);
        cnt[best]--;
        pos = best;
    }

    cout << p1 << "\n" << p2 << "\n";
    return 0;
}
