#include <iostream>
#include <cstdio>
#include <algorithm>
#include <map>
#include <queue>

using namespace std;

typedef long long LL;
typedef pair<LL, int> PLI;
const int N = 2e5 + 10;
int T, n;
LL a[N];

struct Node
{
    int d, a1, a2, a3;
};
vector<Node> ans;

bool dfs(map<LL, int> &cnt, priority_queue<PLI, vector<PLI>, greater<PLI>> &q)
{
    if(q.size() == 1) return true;
    LL u = q.top().first;
    if(cnt[u] == 1) return false;
    vector<int> g;
    int c = cnt[u];
    for(int i = 1;i <= c; ++ i)
        g.push_back(q.top().second), q.pop();
    cnt.erase(u);

    for(LL x = 0;x <= c / 2; ++ x)
    {
        LL y = (c - x * 2) / 3;
        if(2 * x + 3 * y != c) continue;
        LL res = q.size() + x + y;
        int u2 = (cnt.count(2 * u)? cnt[2 * u] : 0);
        int u3 = (cnt.count(3 * u)? cnt[3 * u] : 0);
        if(res > 1)
        {
            if(u2 + x == 1) continue;
            if(u3 + y == 1) continue;
        }   
        
        int idx = 0, sz = ans.size();
        for(LL i = 0;i < y; ++ i)
        {
            int p1 = g[idx], p2 = g[idx + 1], p3 = g[idx + 2];
            ans.push_back({3, p1, p2, p3});
            q.push({3 * u, min({p1, p2, p3})});
            cnt[3 * u] ++, idx += 3;
        }
        for(LL i = 0;i < x; ++ i)
        {
            int p1 = g[idx], p2 = g[idx + 1];
            ans.push_back({2, p1, p2, 0});
            q.push({2 * u, min(p1, p2)});
            cnt[2 * u] ++, idx += 2;
        }

        if(dfs(cnt, q)) return true;
        ans.resize(sz);
        for(LL i = 1;i <= x + y; ++ i) q.pop();
        cnt[3 * u] -= y;
        if(cnt[3 * u]) cnt.erase(3 * u);
        cnt[2 * u] -= x;
        if(cnt[2 * u]) cnt.erase(2 * u);
    }
    cnt[u] = c;
    for(int i = 0;i < c; ++ i)
        q.push({u, g[i]});
    return false;
}

void solve()
{
    priority_queue<PLI, vector<PLI>, greater<PLI>> q;
    map<LL, int> cnt;
    for(int i = 1;i <= n; ++ i)
        q.push({a[i], i}), cnt[a[i]] ++;

    if(!dfs(cnt, q)) cout << "No" << endl;
    else 
    {
        cout << "Yes" << endl;
        cout << ans.size() << endl;
        for(auto x : ans)
        {
            cout << x.d << " " << x.a1 << " " << x.a2 << " ";
            if(x.d == 3) cout << x.a3;
            cout << endl;
        }
    }
}

int main()
{
    cin >> T;
    while(T --)
    {
        ans.clear();
        cin >> n;
        for(int i = 1;i <= n; ++ i)
            cin >> a[i];
        solve();
    }
    return 0;
}