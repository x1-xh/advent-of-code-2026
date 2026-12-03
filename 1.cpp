#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ifstream in("input.txt");
    unordered_map<long long, int> cnt;
    long long x;
    while (in >> x)
        cnt[x]++;

    vector<pair<int, long long>> v;
    for (auto &[id, c] : cnt)
        v.push_back({c, id});
    sort(v.begin(), v.end());

    int n = v.size();
    long long p1 = v[n - 1].second * v[n - 2].second * v[n - 3].second;
    long long p2 = v[0].second * v[1].second * v[2].second;

    cout << p1 << "\n" << p2 << "\n";
    return 0;
}
