#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
typedef long long ll;
const int N=3000001;
int n,b[N],fa[N];
ll f1[N],f2[N],g1[N],g2[N],h1[N],h2[N];
vector<int> a[N];
void dfs(int x)
{
    f1[x]=f2[x]=max(b[x],0);
    for(int i:a[x])
    {
        if(i==fa[x]) continue;
        fa[i]=x;
        dfs(i);
        f2[x]=min(max(f2[x],f1[i]+max(b[x]-b[i],0)),max(f1[x],f2[i]+max(b[x]-f2[i],0ll)));
        f1[x]=max(f1[x],f1[i]+max(b[x]-b[i],0));
    }
}
void dfs2(int x)
{
    h1[a[x].size()]=g1[x]+max(b[x]-b[fa[x]],0);
    h2[a[x].size()]=g2[x]+max(b[x]-f2[fa[x]],0ll);
    for(int i=a[x].size()-1;i>=0;--i)
    {
        if(a[x][i]==fa[x])
        {
            h1[i]=h1[i+1];
            h2[i]=h2[i+1];
            continue;
        }
        h1[i]=max(h1[i+1],f1[a[x][i]]+max(b[x]-b[a[x][i]],0));
        h2[i]=min(max(h2[i+1],f1[a[x][i]]+max(b[x]-b[a[x][i]],0)),max(h1[i+1],f2[a[x][i]]+max(b[x]-f2[a[x][i]],0ll)));
    }
    ll w1=max(b[x],0),w2=max(b[x],0);
    for(int i=0;i<a[x].size();++i)
    {
        if(a[x][i]==fa[x]) continue;
        g1[a[x][i]]=max(w1,h1[i+1]);
        g2[a[x][i]]=min(max(w2,h1[i+1]),max(w1,h2[i+1]));
        w2=min(max(w2,f1[a[x][i]]+max(b[x]-b[a[x][i]],0)),max(w1,f2[a[x][i]]+max(b[x]-f2[a[x][i]],0ll)));
        w1=max(w1,f1[a[x][i]]+max(b[x]-b[a[x][i]],0));
    }
    for(int i=0;i<a[x].size();++i)
    {
        if(a[x][i]==fa[x]) continue;
        dfs2(a[x][i]);
    }
}
int main()
{
    int T;
    scanf("%d",&T);
    while(T--)
    {
        scanf("%d",&n);
        for(int i=1;i<=n;++i) a[i].clear();
        for(int i=1;i<=n;++i)
        {
            scanf("%d",&b[i]);
        }
        for(int i=1;i<=n-1;++i)
        {
            int x,y;
            scanf("%d%d",&x,&y);
            a[x].push_back(y);
            a[y].push_back(x);
        }
        fa[1]=0;
        dfs(1);
        dfs2(1);
        ll s=1e18;
        for(int x=1;x<=n;++x)
        {
            ll w2=min(max(f2[x],g1[x]+max(b[x]-b[fa[x]],0)),max(f1[x],g2[x]+max(b[x]-g2[x],0ll)));
            ll w1=max(f1[x],g1[x]+max(b[x]-b[fa[x]],0));
            s=min(s,w2+(w1-b[x]));
        }
        printf("%lld\n",s);
    }
    return 0;
}