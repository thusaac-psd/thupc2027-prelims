//代码来源：https://www.luogu.com.cn/record/195943357
#include<iostream>
#include<string>
#include<queue>
using namespace std;
#define mid (((l)+(r))>>1)
int n,nn=1,m,ed[1500005],son[5000'005][27],f[15000'005],fa[15000'005],dep[15000'005];
bool vis1[30000'005],vis2[30000'005];
vector<int> g[15000'005];
int ql,qr,q[3000005];
bool ised[15000'005];
string s[150005];
int insert(string str)
{
	int p=1;
	for(char ch:str)
	{
		if(!son[p][ch-'a'])	fa[son[p][ch-'a']=++nn]=p,dep[nn]=dep[p]+1;
		p=son[p][ch-'a'];
	}
	return p;
}
bool ok(int k)
{
	for(int i=1;i<=2*nn;i++)	vis1[i]=vis2[i]=0;
	q[ql=qr=0]=ed[1]*2-1;
	auto extend1=[&](int x){if(!vis1[x])vis1[x]=1,q[++qr]=x;};
	while(ql<=qr)
	{
		int u=q[ql++];
		if(u%2==1)
		{
			if(dep[(u+1)/2]>=k)	extend1(u+1);
			if(u>1)				extend1(fa[(u+1)/2]*2-1);
		}
		else
		{
			for(int v:g[u/2])	extend1(v*2);
			if(ised[u/2])	extend1(u-1);
		}
	}
	q[ql=qr=0]=ed[1]*2-1;
	auto extend2=[&](int x){if(!vis2[x])vis2[x]=1,q[++qr]=x;};
	while(ql<=qr)
	{
		int u=q[ql++];
		if(u%2==1)
		{
			if(dep[(u+1)/2]>=k)	extend2(u+1);
			extend2(f[(u+1)/2]*2-1); 
		}
		else
		{
			for(int i=0;i<26;i++)
				if(fa[son[u/2][i]]==u/2)
					extend2(son[u/2][i]*2-1);
			if(ised[u/2])	extend1(u-1);
		}
	}
	for(int i=2;i<=n;i++)
		if(!(vis1[ed[i]*2] && vis2[ed[i]*2]))
			return false;
	return true;
}
int main()
{
	cin>>n;
	int l=1,r=0,ans=0;
	qr=-1;
	for(int i=1;i<=n;i++)	cin>>s[i],ed[i]=insert(s[i]),ised[ed[i]]=i,r=max(r,(int)s[i].size());
	for(int i=0;i<26;i++)
		if(!son[1][i])	son[1][i]=1;
		else	f[son[1][i]]=1,q[++qr]=son[1][i];
	while(ql<=qr)
	{
		int u=q[ql++];
		for(int i=0;i<26;i++)
			if(son[u][i])	f[son[u][i]]=son[f[u]][i],q[++qr]=son[u][i];
			else			son[u][i]=son[f[u]][i];
	}
	for(int i=1;i<=nn;i++)
		if(f[i])
			g[f[i]].push_back(i);
	while(l<=r)
		if(ok(mid))	ans=mid,l=mid+1;
		else				r=mid-1;
	cout<<ans<<endl;
}