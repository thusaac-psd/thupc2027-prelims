#include<bits/stdc++.h>
using namespace std;
using itn = int;
using ll = int64_t;
#define endl '\n'
const int maxn = 200083, mx2 = 60, mx3 = 38;
ll a[maxn]; pair<int, int> ps[maxn];
vector<int> idxs[mx3][mx2];
int reqs[mx2];
bool solve(int n, vector<array<int, 3>> &dest)
{
    int i, j;
    ll sm = 0;
    for (i=1; i<=n; i++) sm += a[i];
    for (i=0; i<mx3; i++)
        for (j=0; j<mx2; j++)
            idxs[i][j].clear();
    for (i=1; i<=n; i++)
    {
        ll d = sm / a[i];
        if (d*a[i] != sm) return false;
        else
        {
            int c2 = 0, c3 = 0;
            c2 = __builtin_ctzll(d); d >>= c2;
            while (d % 3 == 0) c3++, d /= 3;
            if (d>1) return false;
            ps[i] = {c3, c2};
            idxs[c3][c2].push_back(i);
        }
    }
    for (i=mx3-1; i>0; i--)
    {
        int req = 0;
        for (j=0; j<mx2; j++)
        {
            reqs[j] = req;
            int cnt = idxs[i][j].size() - req*2;
            if (cnt < 0) req = -cnt;
            else req = (3-cnt%3)%3;
        }
        if (req) return false;
        for (j=mx2-1; j; j--)
        {
            int u = reqs[j];
            while (u--)
            {
                int v = idxs[i][j].back(); idxs[i][j].pop_back();
                int w = idxs[i][j].back(); idxs[i][j].pop_back();
                dest.push_back({v, w, -1});
                idxs[i][j-1].push_back(min(v, w));
            }
        }
        for (j=0; j<mx2; j++)
        {
            while (not idxs[i][j].empty())
            {
                int v = idxs[i][j].back(); idxs[i][j].pop_back();
                int w = idxs[i][j].back(); idxs[i][j].pop_back();
                int x = idxs[i][j].back(); idxs[i][j].pop_back();
                dest.push_back({v, w, x});
                idxs[i-1][j].push_back(min(v, min(w, x)));
            }
        }
    }
    for (i=mx2-1; i>0; i--)
    {
        while (not idxs[0][i].empty())
        {
            int v = idxs[0][i].back(); idxs[0][i].pop_back();
            int w = idxs[0][i].back(); idxs[0][i].pop_back();
            dest.push_back({v, w, -1});
            idxs[0][i-1].push_back(min(v, w));
        }
    }
    return true;
}
int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int $; cin >> $;
    while ($--)
    {
        int n; cin >> n;
        int i; ll sm = 0;
        for (i=1; i<=n; i++) cin >> a[i], sm += a[i];
        vector<array<int, 3>> dst;
        if (not solve(n, dst)) cout << "No" << endl;
        else
        {
            cout << "Yes" << endl;
            cout << dst.size() << endl;
            for (auto &d : dst)
            {
                int x;
                cout << (x = (d[2] == -1 ? 2 : 3));
                for (i=0; i<x; i++) cout << ' ' << d[i];
                // for (i=0; i<x; i++) assert(a[d[i]] >= 0 and a[d[i]] == a[d[0]]);
                cout << endl;
                // for (i=1; i<x; i++) a[d[0]] += a[d[i]], a[d[i]] = -1;
            }
            // cout << flush;
            // int tcnt = 0;
            // for (i=1; i<=n; i++) assert(a[i] == -1 or a[i] == sm);
            // for (i=1; i<=n; i++) tcnt += a[i] >= 0;
            // assert(tcnt == 1);
        }
    }
}
