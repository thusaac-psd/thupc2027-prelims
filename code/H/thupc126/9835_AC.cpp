#include<iostream>
#include<vector>
using namespace std;
int T,n,a[2000010];
vector<int> e[2000010];
long long f[2000010],maxf[2000010],ans=0;
void dfs(int now,int fa)
{
    maxf[now]=f[now]+abs(a[now]);
    ans=max(ans,maxf[now]+abs(a[1]));
    for(int i=0;i<e[now].size();i++)
    {
        int t=e[now][i];
        if(t==fa)
        {
            continue;
        }
        f[t]=f[now]+abs(a[now]-a[t]);
        dfs(t,now);
        ans=max(ans,maxf[now]+maxf[t]-f[now]*2);
        maxf[now]=max(maxf[now],maxf[t]);
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>T;
    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            e[i].clear();
        }
        for(int i=1,x,y;i<n;i++)
        {
            cin>>x>>y;
            e[x].emplace_back(y);
            e[y].emplace_back(x);
        }
        ans=f[1]=0;
        dfs(1,1);
        cout<<(ans>>1)<<'\n';
    }
    return 0;
}