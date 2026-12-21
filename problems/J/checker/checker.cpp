#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;

struct FastString {
    int n;
    vector<unsigned char> bit;
    set<int> pos[2];

    explicit FastString(int n_): n(n_), bit(n_, 0) {
        for (int i = 0; i < n; ++i) pos[0].insert(i);
    }
    void toggle(int x) {
        int c = bit[x];
        pos[c].erase(x);
        bit[x] ^= 1;
        pos[c ^ 1].insert(x);
    }
    void press(int p) {
        --p;
        int c = bit[p];
        vector<int> change{p};
        auto it = pos[c].find(p);
        if (it != pos[c].begin()) change.push_back(*prev(it));
        if (next(it) != pos[c].end()) change.push_back(*next(it));
        for (int x : change) toggle(x);
    }
    string str() const {
        string result(n, '0');
        for (int i = 0; i < n; ++i) result[i] = char('0' + bit[i]);
        return result;
    }
};

int main(int argc, char *argv[]) {
    registerTestlibCmd(argc, argv);
    int T = inf.readInt();
    for (int tc = 1; tc <= T; ++tc) {
        setTestCase(tc);
        int n = inf.readInt();
        string target = inf.readToken();
        int m = ouf.readInt(-1, n - 1, "k");
        bool possible = target[0] == target[1] || target[n - 1] == target[n - 2];
        for (int i = 0; i + 2 < n; ++i)
            possible |= target[i] == target[i + 1] && target[i + 1] == target[i + 2];

        if (m == -1) {
            if (possible) quitf(_wa, "a solution exists");
            continue;
        }
        if (!possible) quitf(_wa, "the answer must be -1");
        if (m < 0 || m > n - 1) quitf(_wa, "too many operations");
        FastString cur(n);
        for (int i = 0; i < m; ++i) cur.press(ouf.readInt(1, n));
        if (cur.str() != target) quitf(_wa, "the resulting string is incorrect");
    }
    if (!ouf.seekEof()) quitf(_wa, "extra output tokens");
    quitf(_ok, "accepted");
}
