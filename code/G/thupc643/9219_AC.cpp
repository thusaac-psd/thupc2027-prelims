#include<bits/stdc++.h>
using namespace std;
struct edge{
	long long u,v,w;
}a[300005];
long long n,m,s,l;
vector<long long>g[300005],rg[300005];
long long fa[300005];
bool inq[300005];
bool reach[300005];
bool gett[300005];
bool cmp(edge x,edge y){
	return x.w>y.w;
}
long long findr(long long x){
	return fa[x]=(fa[x]==x?x:findr(fa[x]));
}
int main(){

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin>>n>>m;
	long long i;
	for(i=1;i<=m;i++)
	{
		cin>>a[i].u>>a[i].v>>a[i].w;
		g[a[i].u].push_back(a[i].v);
		rg[a[i].v].push_back(a[i].u);
	}
	cin>>s>>l;
	for(i=1;i<=l;i++)
	{
		long long q;
		cin>>q;
		inq[q]=true;
	}
	vector<long long>st={s};
	reach[s]=true;
	while(!st.empty())
	{
		long long now=st.back();
		st.pop_back();
		for(i=0;i<g[now].size();i++)
		{
			if(!reach[g[now][i]])
			{
				reach[g[now][i]]=true;
				st.push_back(g[now][i]);
			}
		}
	}
	st.clear();
	for(i=1;i<=n;i++)
	{
		if(inq[i])
		{
			gett[i]=true;
			st.push_back(i);
		}
	}
	while(!st.empty())
	{
		long long now=st.back();
		st.pop_back();
		for(i=0;i<rg[now].size();i++)
		{
			if(!gett[rg[now][i]])
			{
				gett[rg[now][i]]=true;
				st.push_back(rg[now][i]);
			}
		}
	}
	vector<edge>nw;
	long long ans=0;
	for(i=1;i<=m;i++)
	{
		if(!reach[a[i].u]||!gett[a[i].v])
		{
			continue;
		}
		long long nu=(inq[a[i].u]?0:a[i].u);
		long long nv=(inq[a[i].v]?0:a[i].v);
		ans+=a[i].w;
		nw.push_back({nu,nv,a[i].w});
	}
	sort(nw.begin(),nw.end(),cmp);
	for(i=0;i<=n;i++)
	{
		fa[i]=i;
	}
	for(i=0;i<nw.size();i++)
	{
		long long fu=findr(nw[i].u);
		long long fv=findr(nw[i].v);
		if(fu==fv)
		{
			continue;
		}
		ans-=nw[i].w;
		fa[fu]=fv;
	}
	cout<<ans;

	return 0;
}
