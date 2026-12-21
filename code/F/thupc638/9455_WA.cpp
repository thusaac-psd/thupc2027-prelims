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
map<LL, int> cnt;

struct Node
{
    int d, a1, a2, a3;
};
vector<Node> ans;

void solve()
{
    priority_queue<PLI, vector<PLI>, greater<PLI>> q;
    for(int i = 1;i <= n; ++ i)
        q.push({a[i], i});
    while(q.size() > 1)
    {
        LL u = q.top().first;
        if(cnt[u] == 1)
        {
            cout << "No" << endl;
            return ;
        }
        vector<int> g;
        int c = cnt[u];
        for(int i = 1;i <= c; ++ i)
            g.push_back(q.top().second), q.pop();
        cnt.erase(u);

        LL x = -1, y = -1;
        for(LL i = 0;i <= c / 2; ++ i)
        {
            LL j = (c - i * 2) / 3;
            if(2 * i + 3 * j != c) continue;

            LL res = q.size() + i + j;
            int u2 = (cnt.count(2 * u)? cnt[2 * u] : 0);
            int u3 = (cnt.count(3 * u)? cnt[3 * u] : 0);
            bool ok = true;
            if(res > 1)
            {
                if(u2 + i == 1) ok = false;
                if(u3 + j == 1) ok = false;
            }
            if(ok)
            {
                x = i, y = j;
                break;
            }
        }
        if(x == -1)
        {
            cout << "No" << endl;
            return ;
        }

        y = (c - 2 * x) / 3;
        int idx = 0;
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
    }

    cout << "Yes" << endl;
    cout << ans.size() << endl;
    for(auto x : ans)
    {
        cout << x.d << " " << x.a1 << " " << x.a2 << " ";
        if(x.d == 3) cout << x.a3;
        cout << endl;
    }
}

int main()
{
    cin >> T;
    while(T --)
    {
        cnt.clear(), ans.clear();
        cin >> n;
        for(int i = 1;i <= n; ++ i)
        {
            cin >> a[i];
            cnt[a[i]] ++;
        }
        solve();
    }
    return 0;
}