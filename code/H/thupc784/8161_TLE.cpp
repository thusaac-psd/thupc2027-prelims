//队内板子使用的模板代码来自 北京大学-摆烂人 下载链接找不到了。可能会有板子内容相同的情况。
#include<bits/stdc++.h>
#define int long long
#define dz(u,v) (max(0ll,a[u]-a[v]))
#define df(u,v) (max(0ll,a[v]-a[u]))
using namespace std;
int T;
int n;
vector<int> to[2000006];
int a[2000006];
int ans;
int z[2000006],f[2000006];
vector<int> qz[2000006],hz[2000006],qf[2000006],hf[2000006];
void dfs1(int nx,int fa)
{
    // cerr<<"dfs1: "<<nx<<' '<<fa<<'\n';
    int sz = to[nx].size();
    for(int i=0;i<sz;i++)
    {
        int v = to[nx][i];
        if(v == fa) continue;
        dfs1(v,nx);
    }
    for(int i=0;i<sz;i++)
    {
        int v = to[nx][i];
        if(v == fa)
        {
            qz[nx].push_back(0);
        }
        else qz[nx].push_back(z[v]+dz(nx,v));
        // cerr<<nx<<' '<<fa<<' '<<qz[nx][i]<<'\n';
        if(i)   qz[nx][i]=max(qz[nx][i],qz[nx][i-1]);
        // cerr<<nx<<' '<<fa<<' '<<qz[nx][i]<<'\n';
    }
    for(int i=sz-1;i>=0;i--)
    {
        int v = to[nx][i];
        if(v == fa)
        {
            hz[nx].push_back(0);
        }
        else hz[nx].push_back(z[v]+dz(nx,v));
        if(sz-1-i)   hz[nx][sz-1-i]=max(hz[nx][sz-1-i],hz[nx][sz-2-i]);
    }
    z[nx]=max(a[nx],qz[nx][sz-1]);
    for(int i=0;i<sz;i++)
    {
        int v = to[nx][i];
        if(v == fa)
        {
            qf[nx].push_back(0);
        }
        else qf[nx].push_back(f[v]+df(nx,v));
        if(i)   qf[nx][i]=max(qf[nx][i],qf[nx][i-1]);
    }
    for(int i=sz-1;i>=0;i--)
    {
        int v = to[nx][i];
        if(v == fa)
        {
            hf[nx].push_back(0);
        }
        else hf[nx].push_back(f[v]+df(nx,v));
        if(sz-1-i)   hf[nx][sz-1-i]=max(hf[nx][sz-1-i],hf[nx][sz-2-i]);
    }
    f[nx]=max(-a[nx],qf[nx][sz-1]);
}
void dfs2(int nx,int fa,int wz,int wf)
{
    // cerr<<"dfs2: "<<nx<<' '<<fa<<' '<<wz<<' '<<wf<<'\n';
    int sz = to[nx].size();
    for(int i=0;i<sz;i++)
    {
        int v = to[nx][i];
        if(v == fa) continue;
        int tz = z[v];
        int tf = f[v];
        // cerr<<' '<<tz<<' '<<tf<<' '<<nx<<' '<<i-1<<' '<<sz-2-i<<'\n';
        int ssz = max(wz,max((i-1>=0ll)?qz[nx][i-1]:0ll,(sz-2-i>=0)?hz[nx][sz-2-i]:0ll));
        int sf = max(wf,max((i-1>=0ll)?qf[nx][i-1]:0ll,(sz-2-i>=0)?hf[nx][sz-2-i]:0ll));
        // cerr<<tz<<' '<<tf<<' '<<ssz<<' '<<sf<<'\n';
        int d = dz(v,nx);
        // cerr<<tz<<' '<<tf<<' '<<ssz<<' '<<sf<<'\n';
        if(!d)
        {
            swap(tz,tf);
            swap(ssz,sf);
            d = df(v,nx);
            //min_x\{max(sz+x,tz)+max(sf,tf+d-x) | x\in [0,d]\};
        }
        int x = tz-ssz;
        x=max(x,0ll);
        x=min(x,d);
        ans=min(ans,max(ssz+x,tz)+max(sf,tf+d-x));
        dfs2(v,nx,max(wz,max((i-1>=0ll)?qz[nx][i-1]:0ll,(sz-2-i>=0)?hz[nx][sz-2-i]:0ll))+dz(v,nx),max(wf,max((i-1>=0ll)?qf[nx][i-1]:0ll,(sz-2-i>=0)?hf[nx][sz-2-i]:0ll))+df(v,nx));
    }
}

signed main()
{
    cin>>T;
    while(T--)
    {
        ans=1e18;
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
            to[x].push_back(y);
            to[y].push_back(x);
        }
        if(n==1)
        {
            cout<<max(a[1],-a[1])<<'\n';
            continue;
        }
        dfs1(1,0);
        dfs2(1,0,0,0);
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