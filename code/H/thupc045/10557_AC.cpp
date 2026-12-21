#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
int _;
int n;
int a[N];
vector<int>g[N];
void dfs(int u,int f)
{
    for(auto v:g[u])
    {
        if(v==f)continue;
        dfs(v,u);
    }
}
long long xx[N],yy[N];
long long del[N];
long long ans=0;
long long find(int u,int f,long long mid)
{
	long long res=-mid*2;
    for(auto v:g[u])
    {
        if(v==f)continue;
        res+=min(xx[u]+mid,xx[v]);
        res+=min(yy[u]+mid,yy[v]);
        long long d1=min(xx[u]+mid,xx[v]+del[v])-min(xx[u]+mid,xx[v]);
        long long d2=min(yy[u]+mid,yy[v]+del[v])-min(yy[u]+mid,yy[v]);
        res+=min(d1,d2);
    }
    return res;
}
void calc(int u,int f)
{
	del[u]=0;
    if(a[u]>0)xx[u]=a[u],yy[u]=0;
    else xx[u]=0,yy[u]=-a[u];
    vector<long long>tp;
    for(auto v:g[u])
    {
        if(v==f)continue;
        calc(v,u);
        tp.push_back(max(0ll,xx[v]-xx[u]));
        tp.push_back(max(0ll,yy[v]-yy[u]));
        tp.push_back(max(0ll,xx[v]+del[v]-xx[u]));
        tp.push_back(max(0ll,yy[v]+del[v]-yy[u]));
    }
    if(tp.size()==0) return;
    sort(tp.begin(),tp.end());
    long long l=0,r=tp.size()-1;
    while(l<r)
    {
    	int mid=(l+r)/2;
    	if(find(u,f,tp[mid])<=find(u,f,tp[mid]+1)) l=mid+1;
    	else r=mid;
	}
	long long res1=tp[l];
	l=0,r=tp.size()-1;
	while(l<r)
	{
		int mid=(l+r)/2;
		if(find(u,f,tp[mid])-1<=find(u,f,tp[mid]+1)) l=mid+1;
		else r=mid;
	}
	long long res2=tp[l];
	ans-=find(u,f,res1);
	xx[u]+=res1,yy[u]+=res1;
	del[u]=res2-res1;
//	printf("%d:(%lld %lld) %lld %lld\n",u,res1,res2,xx[u],yy[u]);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>_;
    while(_--)
    {
        
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            g[i].clear();
        }
        ans=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            ans+=abs(a[i]);
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        calc(1,0);
        cout<<ans<<'\n';
    }
}
/*
1
9
0 1 1 1 1 2 2 2 2
1 2
1 3
1 4
1 5
2 6
3 7
4 8
5 9

4(not 6)
*/