#include<bits/stdc++.h>
//#define int long long
#define ll long long
#define my_max(x,y) ((x)>(y)?(x):(y))
#define dz(u,v) (my_max(0,a[u]-a[v]))
#define df(u,v) (my_max(0,a[v]-a[u]))
using namespace std;
int T;
int n;
vector<int> to[2000006];
int a[2000006];
ll ans;
ll z[2000006],f[2000006];
vector<ll> qz[2000006],hz[2000006],qf[2000006],hf[2000006];
void dfs1(int nx,int fa)
{
    int sz = to[nx].size();
    for(int i=0;i<sz;i++)
    {
        int v = to[nx][i];
        if(v == fa) continue;
        dfs1(v,nx);
    }
    qz[nx].resize(sz);
    hz[nx].resize(sz);
    qf[nx].resize(sz);
    hf[nx].resize(sz);
    for(int i=0;i<sz;i++) {
        int v = to[nx][i];
        if(v == fa)
        {
            qz[nx][i]=0;
        }
        else qz[nx][i]=z[v]+dz(nx,v);
        if(i)   qz[nx][i]=my_max(qz[nx][i],qz[nx][i-1]);
        if(v == fa)
        {
            qf[nx][i]=0;
        }
        else qf[nx][i]=f[v]+df(nx,v);
        if(i)   qf[nx][i]=my_max(qf[nx][i],qf[nx][i-1]);
    }
    for(int i=sz-1;i>=0;i--) {
        int v = to[nx][i];
        if(v == fa)
        {
            hz[nx][sz-1-i]=0;
        }
        else hz[nx][sz-1-i]=z[v]+dz(nx,v);
        if(sz-1-i)   hz[nx][sz-1-i]=my_max(hz[nx][sz-1-i],hz[nx][sz-2-i]);
        if(v == fa)
        {
            hf[nx][sz-1-i]=0;
        }
        else hf[nx][sz-1-i]=f[v]+df(nx,v);
        if(sz-1-i)   hf[nx][sz-1-i]=my_max(hf[nx][sz-1-i],hf[nx][sz-2-i]);
    }
    z[nx]=my_max(1ll*a[nx],qz[nx][sz-1]);
    f[nx]=my_max(-1ll*a[nx],qf[nx][sz-1]);
}
void dfs2(int nx,int fa,ll wz,ll wf)
{
    // cerr<<"dfs2: "<<nx<<' '<<fa<<' '<<wz<<' '<<wf<<'\n';
    int sz = to[nx].size();
    for(int i=0;i<sz;i++)
    {
        int v = to[nx][i];
        if(v == fa) continue;
        ll tz = z[v];
        ll tf = f[v];
        // cerr<<' '<<tz<<' '<<tf<<' '<<nx<<' '<<i-1<<' '<<sz-2-i<<'\n';
        ll ssz = my_max(wz,my_max((i-1>=0)?qz[nx][i-1]:0ll,(sz-2-i>=0)?hz[nx][sz-2-i]:0ll));
        ll sf = my_max(wf,my_max((i-1>=0)?qf[nx][i-1]:0ll,(sz-2-i>=0)?hf[nx][sz-2-i]:0ll));
        // cerr<<tz<<' '<<tf<<' '<<ssz<<' '<<sf<<'\n';
        ll d = dz(v,nx);
        // cerr<<tz<<' '<<tf<<' '<<ssz<<' '<<sf<<'\n';
        if(!d)
        {
            swap(tz,tf);
            swap(ssz,sf);
            d = df(v,nx);
            //min_x\{my_max(sz+x,tz)+my_max(sf,tf+d-x) | x\in [0,d]\};
        }
        ll x = tz-ssz;
        x=my_max(x,0ll);
        x=min(x,d);
        ans=min(ans,my_max(ssz+x,tz)+my_max(sf,tf+d-x));
        dfs2(v,nx,my_max(wz,my_max((i-1>=0ll)?qz[nx][i-1]:0ll,(sz-2-i>=0)?hz[nx][sz-2-i]:0ll))+dz(v,nx),my_max(wf,my_max((i-1>=0ll)?qf[nx][i-1]:0ll,(sz-2-i>=0)?hf[nx][sz-2-i]:0ll))+df(v,nx));
    }
}

signed main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    //freopen("data.in","r",stdin);
    cin>>T;
    while(T--)
    {
        ans=1ll<<60;
        cin>>n;
        for(int i=1;i<=n;i++)   to[i].clear();
        for(int i=1;i<=n;i++)   qz[i].clear();
        for(int i=1;i<=n;i++)   qf[i].clear();
        for(int i=1;i<=n;i++)   hz[i].clear();
        for(int i=1;i<=n;i++)   hf[i].clear();
        for(int i=1;i<=n;i++)   cin>>a[i];
        for(int i=1;i<n;i++)
        {
            int x,y;
            cin>>x>>y;
            // scanf("%d%d",&x,&y);
            to[x].push_back(y);
            to[y].push_back(x);
        }
        if(n==1)
        {
            cout<<my_max(a[1],-a[1])<<'\n';
            continue;
        }
        //int ST=clock();
        dfs1(1,0);
        dfs2(1,0,0,0);
        //int ED=clock();
        //printf("time: %.6lf\n",1.0*(ED-ST)/CLOCKS_PER_SEC);
        cout<<ans<<'\n';
    }
    return 0;
}

/*
1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
*/