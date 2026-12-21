#include<bits/stdc++.h>

using namespace std;

#define int long long

const int maxn = 5e5 + 10;
int n,a[maxn],sum;

int mp,mq;

int head[63][40],nxt[maxn];
int cnt[50],id[maxn],ne[maxn],tp[50];
vector<int> G[maxn];


int cty,tot;
int newnode()
{
    int u = ++tot;
    G[u].clear();
    id[u] = ne[u] = 0;
    return u;
}

void push(int &x,int y)
{
    ne[y] = x;
    x = y;
}
int pop(int &x)
{
    int u = x;
    x = ne[u];
    return u;
}

bool cf(int u,int k)
{
    if(cty + k - 1 > n) return 0;
    cty += k - 1;
    for(int i = 0;i < k;i++) G[u].push_back(newnode());
    return 1;
}

bool build()
{
    cty = 1,tot = 0;
    int rt = newnode();
    
    memset(cnt,0,sizeof(cnt));
    push(cnt[0],rt);

    for(int p = 0;p <= mp;p++) 
    {
        for(int q = 0;q <= mq;q++) for(int i = head[p][q];i;i = nxt[i])
        {
            int j = q;
            while(j >= 0 && !cnt[j]) j--;
            // 最大的有值的东西
            if(j < 0) return 0;

            int u = pop(cnt[j]);
            while(j < q)
            {
                if(!cf(u,3)) return 0;
                j++;
                push(cnt[j],G[u][1]);
                push(cnt[j],G[u][2]);

                u = G[u][0];
            }
            id[u] = i;
        }

        if(p == mp) break;
        memset(tp,0,sizeof(tp));

        for(int q = 0;q <= mq;q++)
        {
            while(cnt[q]) 
            {
                int u = pop(cnt[q]);
                if(!cf(u,2)) return 0;
                push(tp[q],G[u][0]);
                push(tp[q],G[u][1]);
            }
        }

        for(int q = 0;q <= mq;q++) cnt[q] = tp[q];
    }

    // cout << "okok\n";
    for(int q = 0;q <= mq;q++) if(cnt[q]) return 0;
    return 1;
}

int ans[maxn][4],all;

void solve()
{
    cin >> n;

    sum = mp = mq = 0;
    memset(head,0,sizeof(head));

    for(int i = 1;i <= n;i++) cin >> a[i],sum += a[i];
    bool fl = 1;
    for(int i = 1;i <= n;i++)
    {
        if(sum % a[i] != 0)
        {
            fl = 0;
            break;
        }

        int x = sum / a[i];
        int p = 0,q = 0;
        while(!(x & 1)) p++,x >>= 1;
        while(x % 3 == 0) q++,x /= 3;
        if(x != 1)
        {
            fl = 0;
            break;
        }

        nxt[i] = head[p][q];
        head[p][q] = i;
        mp = max(p,mp),mq = max(q,mq);
    }

    if(!fl || !build()) 
    {
        cout << "No\n";

        // cout << fl << '\n';
        return;
    }

    all = 0;
    for(int u = tot;u >= 1;u--) 
    {
        if(!G[u].size()) continue;
        ans[++all][0] = G[u].size();
        id[u] = n+1;

        int k = 0;
        for(int v : G[u])
        {
            ans[all][++k] = id[v];
            id[u] = min(id[u],id[v]);
        }
    }

    cout << "Yes\n";
    cout << all << '\n';
    for(int i = 1;i <= all;i++)
    {
        cout << ans[i][0] << " ";
        for(int j = 1;j <= ans[i][0];j++) cout << ans[i][j] << " ";
        cout << '\n';
    }
    return;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    int t;cin >> t;
    while(t--) solve();
    return 0;
}