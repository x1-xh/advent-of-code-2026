#include <array>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

enum class Kind { Append, Mul, Div, Replace, Oct, Bksp };

struct Button {
    Kind kind;
    long long val = 0;
    string a = "";
    string b = "";
};

Button parseButton(const string &tok) {
    string s = tok.substr(1, tok.size() - 2);
    if (s == "oct")
        return {Kind::Oct};
    if (s == "bksp")
        return {Kind::Bksp};
    if (s[0] == '*')
        return {Kind::Mul, stoll(s.substr(1))};
    if (s[0] == '/')
        return {Kind::Div, stoll(s.substr(1))};
    auto pos = s.find("->");
    if (pos != string::npos)
        return {Kind::Replace, 0, s.substr(0, pos), s.substr(pos + 2)};
    return {Kind::Append, 0, s};
}

long long applyButton(long long v, const Button &btn) {
    switch (btn.kind) {
    case Kind::Append:
        return stoll(v == 0 ? btn.a : to_string(v) + btn.a);
    case Kind::Mul:
        return v * btn.val;
    case Kind::Div:
        return v / btn.val;
    case Kind::Replace: {
        string s = to_string(v);
        string out;
        size_t i = 0;
        while (i < s.size()) {
            if (s.compare(i, btn.a.size(), btn.a) == 0) {
                out += btn.b;
                i += btn.a.size();
            } else {
                out += s[i++];
            }
        }
        return stoll(out);
    }
    case Kind::Oct: {
        ostringstream oss;
        oss << oct << v;
        return stoll(oss.str());
    }
    case Kind::Bksp:
        return v / 10;
    }
    return v;
}

int main() {
    ifstream in("input.txt");
    vector<Button> buttons;
    string tok;
    while (in >> tok) {
        if (tok.size() >= 2 && tok.front() == '[' && tok.back() == ']')
            buttons.push_back(parseButton(tok));
    }

    unordered_set<long long> seen1 = {0};
    vector<long long> frontier = {0};
    for (int step = 0; step < 3; step++) {
        vector<long long> next;
        for (long long v : frontier) {
            for (const auto &btn : buttons) {
                long long nv = applyButton(v, btn);
                if (seen1.insert(nv).second)
                    next.push_back(nv);
            }
        }
        frontier = std::move(next);
    }
    long long p1 = 0;
    for (long long v : seen1)
        p1 += v;

    array<bool, 10000> seen2{};
    queue<int> q;
    seen2[0] = true;
    q.push(0);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (const auto &btn : buttons) {
            long long nv = applyButton(v, btn);
            if (nv >= 0 && nv <= 9999 && !seen2[nv]) {
                seen2[nv] = true;
                q.push(static_cast<int>(nv));
            }
        }
    }
    long long p2 = 0;
    for (int v = 0; v < 10000; v++) {
        if (seen2[v])
            p2 += v;
    }

    cout << p1 << "\n" << p2 << "\n";
    return 0;
}
