#include <bits/stdc++.h>
using namespace std;
#define FILE(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout)
#define ll long long
#define ld long double
#define il inline
#define pli pair <ll, int>
#define fi first
#define se second
#define ls (p << 1)
#define rs (p << 1 | 1)
#define pb push_back
#define popc __builtin_popcount
#define inf 1000000000
#define INF 1000000000000000000
const int N = 2e5 + 5;
int T, n; ll a[N];
map <ll, vector <int>> mp;
struct _ {int a, b, c;}; vector <_> op;
void F(vector <int>& vec, ll w, int c, int& sz)
{
    w *= c; if (!mp.count(w)) mp[w] = {};
    if (c == 2) mp[w].pb(vec[sz-2]), op.pb({vec[sz-2], vec[sz-1], 0}), vec.pop_back(), vec.pop_back();
    else mp[w].pb(vec[sz-3]), op.pb({vec[sz-3], vec[sz-2], vec[sz-1]}), vec.pop_back(), vec.pop_back(), vec.pop_back();
    sz -= c;
}
int main()
{
    // FILE("");
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> T;
    while (T--)
    {
        cin >> n; mp.clear(); op.clear(); ll s = 0;
        for (int i = 1; i <= n; i++) 
        {
            cin >> a[i]; if (!mp.count(a[i])) mp[a[i]] = {};
            mp[a[i]].pb(i); s += a[i];
        }
        bool ok = 1;
        while ((int)mp.size() > 1 || (int)(mp.begin()->se).size() > 1)
        {
            ll w = mp.begin()->fi;
            if (s % w) {ok = 0; break;}
            vector <int> vec = mp.begin()->se; int sz = vec.size();
            if (sz == 1) {ok = 0; break;}
            while (sz)
            {
                if (sz & 1) F(vec, w, 3, sz);
                else if ((int)mp[w*2].size() == 1 || sz <= 4) F(vec, w, 2, sz);
                else if (s % (w * 3)) F(vec, w, 2, sz);
                else F(vec, w, 3, sz);
            }
            mp.erase(mp.begin());
        }
        if (ok) 
        {
            cout << "Yes\n";
            for (_ x : op)
            {
                if (x.c) cout << "3 " << x.a << " " << x.b << " " << x.c << "\n";
                else cout << "2 " << x.a << " " << x.b << "\n";
            }
        }  
        else cout << "No\n";
    }
    return 0;
}