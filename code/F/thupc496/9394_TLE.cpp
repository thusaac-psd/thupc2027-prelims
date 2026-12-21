#include<bits/stdc++.h>
#define int long long
#define mod 998244353ll
using namespace std;

int T;
int n;
int a[200010];
int g[100][100];

struct node {
    int k, a, b;
};
vector<node> ans;
int now2[100], now3[100];

bool op(int p, int x) {
    if (x == 0) return 1;
    if (p < 0) return 0;
    if (now2[p] >= x) {
        now2[p] -= x;
        now3[p] += (x / 3) * 2;
        return 1;
    }
    int t = now2[p] / 3;
    now2[p] -= t * 3;
    now3[p] += (x / 3) * 2;
    return op(p - 1, (x - t * 3) * 2);
}

int gc(int x, int y) {
    if (x > y) swap(x, y);
    if (x == 0) return y;
    return gc(y % x, x);
}

set<int> st[100][100];

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> T;
    while (T--) {
        for (int i = 0; i < 60; i++) for (int j = 0; j < 40; j++) g[i][j] = 0, set<int>().swap(st[i][j]);
        for (int j = 0; j < 40; j++) now2[j] = now3[j] = 0;
        vector<node>().swap(ans);
        cin >> n;
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            sum += a[i];
        }
        int d = a[1];
        for (int i = 2; i <= n; i++) d = gc(d, a[i]);
        int nsum = sum / d;
        int tot2 = 0, tot3 = 0;
        while (nsum % 2 == 0) {
            tot2++;
            nsum /= 2;
        }
        while (nsum % 3 == 0) {
            tot3++;
            nsum /= 3;
        }
        if (nsum != 1) {
            cout << "No\n";
            continue;
        }
        bool flg = 1;
        for (int i = 1; i <= n; i++) {
            int now = a[i] / d;
            int cnt2 = 0, cnt3 = 0;
            while (now % 2 == 0) {
                cnt2++;
                now /= 2;
            }
            while (now % 3 == 0) {
                cnt3++;
                now /= 3;
            }
            if (now != 1) {
                flg = 0;
                break;
            }
            g[cnt2][cnt3]++;
            st[cnt2][cnt3].insert(i);
        }
        if (flg == 0) {
            cout << "No\n";
            continue;
        }
        for (int i = 0; i < tot2; i++) {
            for (int j = 0; j < tot3; j++) {
                if (g[i][j] == 0) continue;
                if (g[i][j] == 1) {
                    if (!op(j - 1, 3)) {
                        flg = 0;
                        break;
                    }
                    now2[j]++;
                    g[i][j] = 0;
                }
                else {
                    if (g[i][j] & 1) {
                        now3[j]++;
                        g[i][j] -= 3;
                        g[i][j + 1]++;
                    }
                    now2[j] = (g[i][j] / 2);
                    g[i][j] = 0;
                }
            }
            if (!flg) {
                break;
            }
            if (g[i][tot3] == 0) {}
            else if (g[i][tot3] & 1) {
                flg = 0;
                break;
            }
            else {
                now2[tot3] = g[i][tot3] / 2;
                g[i][tot3] = 0;
            }
            for (int j = 0; j <= tot3; j++) {
                while (now2[j]--) {
                    ans.push_back({ 2,i,j });
                    g[i + 1][j]++;
                }
                while (now3[j]--) ans.push_back({ 3,i,j });
            }
        }
        if (!flg) {
            cout << "No\n";
            continue;
        }
        for (int j = 0; j < tot3; j++) {
            if (g[tot2][j] % 3 != 0) {
                flg = 0;
                break;
            }
            int t = g[tot2][j] / 3;
            g[tot2][j + 1] += t;
            while (t--) ans.push_back({ 3,tot2,j });
            g[tot2][j] = 0;
        }
        if (!flg) {
            cout << "No\n";
            continue;
        }
        cout << "Yes\n";
        for (node t : ans) {
            cout << t.k << ' ';
            int n2 = t.a, n3 = t.b;
            if (t.k == 2) n2++;
            else n3++;
            auto it = st[t.a][t.b].begin();
            int ni = *it;
            st[t.a][t.b].erase(it);
            cout << ni << ' ';
            for (int i = 2; i <= t.k; i++) {
                it= st[t.a][t.b].begin();
                cout << *it << ' ';
                st[t.a][t.b].erase(it);
            }
            st[n2][n3].insert(ni);
            cout << '\n';
        }
    }

    return 0;
}
