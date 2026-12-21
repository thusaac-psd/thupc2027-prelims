#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
typedef long long ll;
const int N=3000001;
int n,b[N];
ll f1[N],f2[N],g1[N],g2[N];
vector<int> a[N];
void dfs(int x,int fa)
{
    f1[x]=f2[x]=max(b[x],0);
    for(int i:a[x])
    {
        if(i==fa) continue;
        dfs(i,x);
        f2[x]=min(max(f2[x],f1[i]+max(b[x]-b[i],0)),max(f1[x],f2[i]+max(b[x]-f2[i],0ll)));
        f1[x]=max(f1[x],f1[i]+max(b[x]-b[i],0));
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
        ll s=1e18;
        for(int i=1;i<=n;++i)
        {
            dfs(i,0);
            s=min(s,f2[i]+(f1[i]-b[i]));
        }
        printf("%lld\n",s);
    }
    return 0;
}