#include <bits/stdc++.h>
using namespace std;
void Ios(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
#define REP(i,a,b) for(int (i)=(a);(i)<=(b);(i)++)
#define DEP(i,a,b) for(int (i)=(a);(i)>=(b);(i)--)
#define fir first
#define sec second
#define pb push_back
#define pii pair<int,int>
#define all(x) x.begin(),x.end()
#define ll long long
#define int long long
#define umap unordered_map
const int maxn=5e5+10;
vector<int> g[maxn];
int a[maxn];
int w[maxn];
void dfs2(int x,int f)
{
    w[x]=a[x]-a[f];
    for(auto it:g[x])
    if(it!=f) dfs2(it,x);
}
struct st
{
    int cnt1,cnt2;
    int free1,free2;
};
st dfs(int x,int f)
{
    st mx={0,0,0,0};
    vector<int> vec1,vec2;
    for(auto it:g[x])
    if(it!=f)
    {
        st p=dfs(it,x);
        mx.cnt1+=p.cnt1;
        mx.cnt2+=p.cnt2;
        mx.free1=max(mx.free1,p.free1);
        mx.free2=max(mx.free2,p.free2);
        vec1.pb(p.free1);vec2.pb(p.free2);
    }
    if(x==1)
    {
        int tmp1=0,tmp2=0;
        if(w[x]>0)
        {
            int u=min(w[x],mx.free2);tmp2=u;
            mx.free2-=u;
            mx.cnt2+=u;
            w[x]-=u;
        }
        else
        {
            int u=min(-w[x],mx.free1);tmp1=u;
            mx.free1-=u;
            mx.cnt1+=u;
            w[x]+=u;
        }
        sort(all(vec1));
        sort(all(vec2));
        int u1=0,u2=0;
        if(vec1.size()>1)
        {
            u1=vec1[vec1.size()-2];
            u2=vec2[vec2.size()-2];
        }
        u1-=tmp1;
        u2-=tmp2;
        u1=max(u1,0ll);u2=max(u2,0ll);
        w[x]-=u1;w[x]+=u2;
        return mx;
    }
    int tmp1=0,tmp2=0;
    if(w[x]>0)
    {
        int u=min(w[x],mx.free2);
        mx.free2-=u;
        mx.cnt2+=u;
        mx.free1+=(w[x]-u);
    }
    else
    {
        int u=min(-w[x],mx.free1);tmp1=u;
        mx.free1-=u;
        mx.cnt1+=u;
        mx.free2+=(-w[x]-u);
        w[x]=0;
    }
    return mx;
}
void solve()
{
    int n;
    cin>>n;
    REP(i,1,n) cin>>a[i];
    REP(i,1,n) g[i].clear();
    REP(i,1,n-1)
    {
        int u,v;
        cin>>u>>v;
        g[u].pb(v);g[v].pb(u);
    }
    dfs2(1,0);
    st p=dfs(1,0);
    cout<<p.cnt1+p.cnt2+(p.free1+p.free2)+abs(w[1])<<"\n";
}
signed main()
{
    Ios();
    int t;
    cin>>t;
    while(t--) solve();
}