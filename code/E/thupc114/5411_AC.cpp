#include<bits/stdc++.h> //hyh
//#define inf 0x3f3f3f3f
#define rep(i, l, r) for (int i = (l); i <= (r); ++ i)
#define dep(i, r, l) for (int i = (r); i >= (l); -- i)
#define add(u, v) g[u].push_back(v)
//#define add(u, v, w) g[u].push_back({v, w})
#define fi first
#define se second
#define lc x << 1
#define rc x << 1 | 1
#define pub push_back
#define sit set < int > :: iterator
#define mat map < int > :: iterator
#define mems(x, v) memset((x), (v), sizeof(x))
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define ppc(x) __builtin_popcount(x)
#define lowbit(x) (x & (-x))
#define chk(k) {cerr << k << "\n";}
#define cas(val, code) case val: code break;
#define pii pair < int, int >
using namespace std;

//#define int long long
//#define ll long long
//#define uint unsigned int
const int N = 1e5 + 5;

pii q[N];
int cnt = 0;
string s;

// void solve(int l, int r, int mid)
// {
//     if (r - l + 1 <= 2) return;
//     q[++cnt] = {l + mid + 2 >> 1, mid + 1 + r >> 1};
//     solve(l, mid, l + mid >> 1), solve(mid + 1, r, mid + r >> 1);
// }

signed main()
{
    //freopen(".in", "r", stdin);
    //freopen(".out", "w", stdout);
    // ios::sync_with_stdio(0);
    // cin.tie(0);
    // cout.tie(0);
    //init();
    int n;
    cin >> n;
    rep(i, 1, (n + 1) / 2)
        q[++cnt] = {i, n / 2 + i - 1};
    // solve(1, n, n + 1 >> 1);
    cout << cnt << endl;
    rep(i, 1, cnt)
        cout << q[i].fi << " " << q[i].se << endl;
    cin >> s;
    s = " " + s;
    int l = 1, r = n;
    rep(i, 1, cnt)
        if (s[i] == '1') l = max(l, q[i].fi), r = min(r, q[i].se);
        else 
        {
            if (l < q[i].fi) r = min(r, q[i].fi - 1);
            else l = max(l, q[i].se + 1);
        }
    cout << l << endl;
    //while(1) _sleep(100);
    return 0;
    //多测全清空
    //注意字符串
    //复杂题目注意数组意义
    //主席树注意指针失效
    //注意贪心
    //序列题注意转化
    //走投无路暴力哈希
}