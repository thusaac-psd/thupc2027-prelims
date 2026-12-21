// Time: 2026-12-13 15:42:58

#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 5;
int T, n;
int a[MAXN];

map<int, int> cnt;
map<int, vector<int>> idx;

struct opt {
    int i, j, k, val;
};
vector<opt> ops;

bool check(map<int, int> &cnt, map<int, vector<int>> &idx) {
    if (cnt.size() == 1 && cnt.begin()->second == 1) return 1;
    if (cnt.empty()) return 0;

    auto it = cnt.begin();
    int v = it->first, c = it->second;
    if (c == 1) return 0;

    cnt.erase(it);
    vector<pair<int, int>> ch;
    for (int i = 0; i * 2 <= c; i++) {
        int rem = c - 2 * i;
        if (rem % 3 == 0) ch.push_back({i, rem / 3});
    }

    sort(ch.begin(), ch.end(), [&](pair<int, int> &a, pair<int, int> &b) -> bool {
        int tag1 = (cnt[3 * v] + a.first == 1) + (cnt[3 * v] + a.second == 1);
        int tag2 = (cnt[3 * v] + b.first == 1) + (cnt[3 * v] + b.second == 1);
        return tag1 < tag2;
    });

    for (auto [x, y] : ch) {
        int beg = ops.size();
        vector<int> used = idx[v];
        int ptr = 0;
        for (int i = 0; i < x; i++) {
            int id1 = used[ptr++], id2 = used[ptr++];
            ops.push_back({id1, id2, -1, 2 * v});
            idx[2 * v].push_back(id1), cnt[2 * v]++;
        }
        for (int i = 0; i < x; i++) {
            int id1 = used[ptr++], id2 = used[ptr++], id3 = used[ptr++];
            ops.push_back({id1, id2, id3, 3 * v});
            idx[3 * v].push_back(id1), cnt[3 * v]++;
        }
        if (check(cnt, idx)) return 1;
        ops.resize(beg);
        if (x > 0) {
            cnt[2 * v] -= x;
            if (cnt[2 * v] == 0) cnt.erase(2 * v);
            for (int i = 0; i < x; i++) idx[2 * v].pop_back();
        }
        if (y > 0) {
            cnt[3 * v] -= y;
            if (cnt[3 * v] == 0) cnt.erase(3 * v);
            for (int i = 0; i < y; i++) idx[3 * v].pop_back();
        }
    }
    cnt[v] = c;
    return 0;
}

void solve() {
    cnt.clear(), idx.clear();
    for (int i = 1; i <= n; i++) cnt[a[i]]++, idx[a[i]].push_back(i);

    if (check(cnt, idx)) {
        cout << "Yes\n";
        cout << ops.size() << "\n";
        for (auto op : ops) {
            if (op.k == -1) cout << op.i << " " << op.j << "\n";
            else cout << op.i << " " << op.j << " " << op.k << "\n";
        }
    } else cout << "No\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    //	freopen("file.in","r",stdin);
    //	freopen("file.out","w",stdout);

    cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; i++) cin >> a[i];
        solve();
    }

    return 0;
}