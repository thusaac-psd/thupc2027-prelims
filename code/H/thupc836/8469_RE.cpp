#include<bits/stdc++.h>
#define int long long
#define QwQ return 0;
#define awa return
#define endl '\n' 
#define fios ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define EPS 1e-8
#define INF 1e18
#define vec(a,n) vector<int> a(n+5,0)
#define vec2(a,n,m) vector< vector<int> > a(n+5,vector<int>(m+5,0))
#define DEBUG "L= "<< setw(2)<< __LINE__ << ":  "  
#ifdef DEBUG
#define print(a) cout<<DEBUG<<#a << ": " <<(a)<<endl
#define prin2(a, b) cout <<DEBUG<<":  "<< #a<<": "<< (a)<<" "<<#b<< ": "<<(b)<<endl
#define prinl(a) do{cout<<DEBUG<<endl;int s=min((int)a.size(),(int)16);for(int i=0;i<s;i++)cout<<setw(4)<<i<<" \n"[i==s-1];int num=0;for(auto i:a){cout<<setw(4)<<i<<"\n "[bool(++num%s)];}cout<<endl;}while(0)
#endif
using namespace std;
typedef pair<int,int> pii;
typedef vector<int> vec;
typedef vector< vector<int> > vec2;
const int CJR=998244353;
const int maxn=1e6+1e3;

vector<int> e[maxn];

void solve()
{
    int n,ans=0;
    cin>>n;
    vec(a,n);
    vec(d,n);
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        e[i].clear();
    }
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    vec(par,n);
    vector<int> id;
    par[1]=-1;
    id.push_back(1);
    for(int i=0;i<id.size();i++)
    {
        int x=id[i];
        for(int y : e[x])
        {
            if(y==par[x])
                continue;
            else
            {
                par[y]=x;
                id.push_back(y);
            }
        }
    }
    
    for(int i=n-1;i>=0;i--)
    {
        int x=id[i];
        int b1=-INF,b2=-INF;
        d[x]=abs(a[x]);
        for(int y : e[x])
        {
            if(par[y]!=x)
                continue;
            int res=d[y]+abs(a[x]-a[y]);
            if(res>b1)
                b2=b1,b1=res;
            else if(res>b2)
                b2=res;
            d[x]=max(d[x],res);
        }
        ans=max(ans,2*abs(a[x]));
        if(b1!=-INF)
            ans=max(ans,abs(a[x])+b1);
        if(b2!=INF)
            ans=max(ans,b1+b2);
    }
    cout<<ans/2<<endl;
}
 
signed main()
{
    fios
    int _=1;
    cin>>_;
    while(_--)
    {
        solve();
    }
    QwQ
}