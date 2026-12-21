#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned ui;
typedef pair<ll,ll> pii;
#define inf 0x3f3f3f3f
#define Inf 0x3f3f3f3f3f3f3f3fll

const int N=2e5+10;

ll n;
vector<int> id[60][60];
struct P{int op,x,y,z;};
vector<P> res;

int solve(int x,int y)
{
    if(!id[x][y].empty())
    {
        int t=id[x][y].back();
        id[x][y].pop_back();
        return t;
    }
    if(x==0&&y==0) return 0;
    int f=0;
    for(int i=0;i<x;i++) if(!id[i][y].empty()) f=1;
    if(f||y==0)
    {
        int u=solve(x-1,y),v;
        if(u==0) return 0;
        v=solve(x-1,y);
        if(v==0) return 0;
        res.push_back({2,u,v,0});
        return min(u,v);
    }
    else
    {
        int u=solve(x,y-1),v,w;
        if(u==0) return 0;
        v=solve(x,y-1);
        if(v==0) return 0;
        w=solve(x,y-1);
        if(w==0) return 0;
        res.push_back({3,u,v,w});
        return min({u,v,w});
    }
}

void Solve()
{
    cin >> n;
    for(int i=0;i<60;i++) for(int j=0;j<60;j++) id[i][j].clear();
    ll t=-1,sum=0;
    for(int i=1;i<=n;i++)
    {
        ll x;
        cin >> x;
        ll tmp=x;
        int c1=0,c2=0;
        while(x%2==0) c1++,x>>=1;
        while(x%3==0) c2++,x/=3;
        if(t==-1) t=x;
        if(t^x) t=-2;
        id[c1][c2].push_back(i);
        sum+=tmp/x;
    }
    if(t==-2)
    {
        cout << "No\n";
        return;
    }
    ll x=sum,c1=0,c2=0;
    while(x%2==0) c1++,x>>=1;
    while(x%3==0) c2++,x/=3;
    if(x>1)
    {
        cout << "No\n";
        return;
    }
    res.clear();
    if(solve(c1,c2)==0)
    {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
    cout << res.size() << '\n';
    for(auto [op,x,y,z]:res)
    {
        cout << op << ' ' << x << ' ' << y << ' ';
        if(op==3) cout << z;
        cout << '\n';
    }
}

int main()
{
    // int t=clock();
    // freopen("gdx.in","r",stdin);
    // freopen("gdx.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while(T--)
    Solve();
    // cerr << clock()-t << '\n';
    return 0;
}