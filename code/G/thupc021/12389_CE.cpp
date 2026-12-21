#include<bits/stdc++.h>
using namespace std;
using pii=pair<int,int>;
const int N=3e5+5;
int n,m,m2,u[N],v[N],w[N],s,k,t;
bool vis[2][N];
long long ans;
struct edge
{
    int u,v,w;
}e[N];
vector<pii>g[2][N];
void dfs(int u,bool k)
{
    for(pii e:g[k][u])
        if(!vis[k][e.second])
        {
            vis[k][e.second]=1;
            dfs(e.first,k);
        }
}
int main()
{
    cin>>n>>m;
    for(int i=0;i<m;i++)
    {
        cin>>u[i]>>v[i]>>w[i];
        g[0][u[i]].push_back({v[i],i});
        g[1][v[i]].push_back({u[i],i});
    }
    cin>>s>>k;
    dfs(0,s);
    while(k--)
    {
        cin>>t;
        dfs(1,t);
    }
    for(int i=0;i<m;i++)
        if(vis[0][i]&&vis[1][i])
        {
            e[m2++]={u[i],v[i],w[i]};
            ans+=w[i];
        }
    sort(e,e+m2,[](const edge&e1,const edge&e2){return e1.w<e2.w;})
    while(n>1&&m2--)
        if((u=find(e[m2].u))!=(v=find(e[m2].v)))
		{
			if(fa[u]<fa[v])
				swap(u,v);
			fa[v]+=exchange(fa[u],v);
			ans-=e[m2].w;
            n--;
		}
    cout<<ans<<'\n';
    return 0;
}