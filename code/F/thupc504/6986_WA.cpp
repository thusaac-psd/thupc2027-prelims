#include <bits/stdc++.h>
#define PB push_back
#define EB emplace_back
using namespace std;
using i64 = long long;

int c[70][70];
i64 nw[70][70];
i64 s[70][70];

struct Operation {
    int i, j, c, tp;
};

void solve() {
    memset(c, 0, sizeof(c));
    memset(nw, 0, sizeof(nw));

    int n;
    cin >> n;

    map<pair<int, int>, set<int>> id;
    vector<Operation> op;

    i64 bs = -1, sum = 0;
    for (int i = 1; i <= n; i++) {
        i64 x;
        cin >> x;
        sum += x;

        int c2 = 0, c3 = 0;
        while (x % 2 == 0) {
            x /= 2;
            c2++;
        }
        while (x % 3 == 0) {
            x /= 3;
            c3++;
        }

        c[c3][c2]++;
        id[{c3, c2}].insert(i);

        if (bs == -1) {
            bs = x;
        } else if (x != bs) {
        	bs = -2;
        }
    }
	
	if (bs == -2) {
		cout << "No\n";
        return;
	}
	
    int C2 = 0, C3 = 0;
    while (sum % 2 == 0) {
        sum /= 2;
        C2++;
    }
    while (sum % 3 == 0) {
        sum /= 3;
        C3++;
    }

    if (bs != sum) {
        cout << "No\n";
        return;
    }

    nw[C3][C2] = 1;
    int k = 0;
    for (int i = C3; ~i; i--) {
        for (int j = 0; j <= C2; j++) {
            s[i][j] = (c[i][j] - nw[i][j]) << j;
            if (j) {
                s[i][j] += s[i][j - 1];
            }
        }

        for (int j = C2; ~j; j--) {
            if (j) {
                i64 nd = max((s[i][j - 1] + (1LL << j) - 1) >> j, 0LL);
                nw[i][j - 1] += nd * 2;
                nw[i][j] -= nd;
                op.PB({i, j - 1, (int)nd, 2});
                k += nd;
            }

            if (nw[i][j] < c[i][j]) {
                cout << "No\n";
                return;
            }

            if (i) {
                i64 dif = nw[i][j] - c[i][j];
                nw[i - 1][j] += 3 * dif;
                op.PB({i - 1, j, (int)dif, 3});
                k += dif;
            }
        }
    }

    cout << "Yes\n" << k << '\n';
    reverse(op.begin(), op.end());
    for (auto &o : op) {
        while (o.c--) {
            cout << o.tp << ' ';
            int f = *id[{o.i, o.j}].begin();
            for (int _ = 0; _ < o.tp; _++) {
                auto it = id[{o.i, o.j}].begin();
                cout << *it << ' ';
                id[{o.i, o.j}].erase(it);
            }

            if (o.tp == 2) {
                id[{o.i, o.j + 1}].insert(f);
            } else {
                id[{o.i + 1, o.j}].insert(f);
            }

            cout << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin >> T;

    while (T--) {
        solve();
    }
}