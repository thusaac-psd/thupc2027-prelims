#include<bits/stdc++.h>
#define ll long long
#define un unsigned
#define INF 214748364719260817
using namespace std;
ll n;
ll a[2000005],d[2000005],xr[2000005],q[2000005];
ll t1[2000005],t2[2000005];
ll t;
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--)
    {
        cin>>n;
        for(ll i=1;i<=n;++i)cin>>a[i],d[i]=xr[i]=q[i]=t1[i]=t2[i]=0;
        ll u,v;
        for(ll i=1;i<n;++i)cin>>u>>v,++d[u],++d[v],xr[u]^=v,xr[v]^=u;
        for(ll i=1;i<=n;++i)
        {
            if(a[i]<0)t1[i]=t2[i]=-a[i];
        }
        ll qh=0,qt=0;
        for(ll i=1;i<=n;++i)
            if(d[i]==1)q[qt++]=i;
        ll cot=n,sr=1;
        while(cot>1)
        {
            ll v=q[qh++],p=xr[v];
            ll dv=a[v]-a[p];
            ll b=t1[v]+((dv>0)?dv:0),av=t2[v]+((dv<0)?dv:0);
            if(b>=t1[p])t2[p]=max(t1[p],av),t1[p]=b;
            else if(b>t2[p])t2[p]=b;
            d[v]=0;xr[p]^=v;--d[p];--cot;
            if(d[p]==1)q[qt++]=p;
            sr=p;
        }
        ll d=a[sr];
        ll b=t1[sr]+max(d,0ll),a=t2[sr]+min(d,0ll);
        cout<<b+max(a,0ll)<<'\n';
    }
}