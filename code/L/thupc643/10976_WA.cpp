#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int inv2=500000004;
const int mx=2005;
int n; ll k; ll a[mx];
vector<int>e[mx]; int d[mx][mx];
ll pw[mx]; ll ans;
inline void solve()
{
    cin>>n>>k;
    for(int i=0;i<n;i++) e[i].clear();
    for(int i=1;i<n;i++) {int u,v; cin>>u>>v; u--;v--; e[u].push_back(v); e[v].push_back(u);}
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++) d[i][j]=-1;
        queue<int>q; q.push(i);
        d[i][i]=0;
        while(!q.empty())
        {
            int x=q.front(); q.pop();
            for(int y:e[x]) if(d[i][y]==-1)
            {
                d[i][y]=d[i][x]+1;
                q.push(y);
            }
        }
    }
    pw[0]=1;
    for(int i=1;i<=n;i++) pw[i]=pw[i-1]*2%mod;
    ll pr=0;
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++)
        if(llabs(a[i]-a[j])==(ll)d[i][j]+k) pr++;
    ans=n%mod;
    if(k>0) {cout<<(ans+pr)%mod<<"\n";return;}
    else if(k==0)
    {
        ans=n%mod;
        for(int l=0;l<n;l++)
        {
            vector<int>par(n,-1),ct(n,0);
            queue<int>q;
            q.push(l);
            par[l]=-2; ct[l]=1;
            while(!q.empty())
            {
                int x=q.front(); q.pop();
                for(int y:e[x]) if(par[y]==-1)
                {
                    par[y]=x;
                    ct[y]=ct[x]+(a[y]==a[l]+d[l][y]?1:0);
                    q.push(y);
                }
            }
            for(int r=0;r<n;r++)
            {
                if(l==r) continue;
                if(a[r]<=a[l]) continue;
                if(a[r]-a[l]==d[l][r])
                {
                    int tp=ct[r]-2;
                    if(tp>=0) ans=(ans+pw[tp])%mod;
                }
            }
        }
        cout<<ans%mod<<"\n";
        return;
    }
    ll c=-k;
    ans=(n+pr)%mod;
    if(c%2==1) {cout<<ans%mod<<"\n"; return;}
    int h=c/2;
    for(int p=0;p<n;p++)
    {
        vector<int>bl(n,-1);
        for(int s:e[p])
        {
            bl[s]=s;
            queue<int>q;
            q.push(s);
            while(!q.empty())
            {
                int x=q.front(); q.pop();
                for(int y:e[x])
                {
                    if(y==p||bl[y]!=-1) continue;
                    bl[y]=s; q.push(y);
                }
            }
        }
        vector<pair<ll,int>>vc;
        for(int v=0;v<n;v++) if(d[p][v]==h) vc.push_back({a[v],bl[v]});
        sort(vc.begin(),vc.end());
        for(int i=0;i<(int)vc.size();)
        {
            int j=i;
            while(j<(int)vc.size()&&vc[j].first==vc[i].first) j++;
            vector<int>bs;
            for(int t=i;t<j;t++) bs.push_back(vc[t].second);
            sort(bs.begin(),bs.end());
            ll pd=1,s1=0,s2=0;
            for(int t=0;t<(int)bs.size();)
            {
                int u=t;
                while(u<(int)bs.size()&&bs[u]==bs[t]) u++;
                int cnt=u-t;
                pd=pd*(1+cnt)%mod;
                s1=(s1+cnt)%mod; s2=(s2+1LL*cnt*cnt)%mod;
                t=u;
            }
            ll x2=(s1*s1%mod-s2+mod)%mod*inv2%mod;
            ll add=(pd-1-s1-x2)%mod;
            add=(add+mod)%mod;
            ans=(ans+add)%mod;
            i=j;
        }
    }
    cout<<ans<<"\n";
    return;
}
int main()
{
    int T; cin>>T;
    while(T--) solve();
    return 0;
}