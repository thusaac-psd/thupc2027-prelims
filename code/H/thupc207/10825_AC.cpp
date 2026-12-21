#include<bits/stdc++.h>
using namespace std;
#define int long long
#define bui __builtin_popcountll
#define pii pair<int,int>
#define se second
#define fi first
#define mid ((l+r)>>1)
#define qwq cout<<"----------------------------------------------------------------------";
const int inf=1e18;
int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void prt(int x){
	if(x<0)putchar('-'),x=-x;
	if(x<10)putchar(x+'0');
	else prt(x/10),putchar(x%10+'0');
}
int ksm(int x,int y,int mod){
	int ans=1;
	while(y){
		if(y&1ll)ans=ans*x%mod;
		y>>=1;
		x=x*x%mod;
	}
	return ans;
}
const int N=2e6+5;
int gcd(int x,int y){return (y)?gcd(y,x%y):x;}
int max(int x,int y){return (x>y)?x:y;}
int min(int x,int y){return (x<y)?x:y;}
int n;
vector<int>v[N];
int fa[N];
int b[N],cmx[N],d[N];
int a[N];
void clear(){
	for(int i=1;i<=n;i++){
		fa[i]=b[i]=cmx[i]=d[i]=a[i]=0;
		v[i].clear();
	}
}
void dfs(int x){
	b[x]=max(0ll,-a[x]);
	for(int i=0;i<v[x].size();i++){
		int u=v[x][i];
		if(u==fa[x])continue;
		fa[u]=x;
		dfs(u);
		if(b[u]+max(0ll,a[u]-a[x])>b[x]){
			cmx[x]=b[x],b[x]=b[u]+max(0ll,a[u]-a[x]);
		}
		else cmx[x]=max(cmx[x],b[u]+max(0ll,a[u]-a[x]));
	}
}
void get(int x){
	for(int i=0;i<v[x].size();i++){
		int u=v[x][i];
		if(u==fa[x])continue;
		d[u]=max(d[x]+max(0ll,a[fa[x]]-a[x]),(b[x]==b[u]+max(0ll,a[u]-a[x]))?cmx[x]:b[x]);
		get(u); 
	}
}
void sl(){
	clear(); 
	n=read();
	for(int i=1;i<=n;i++){
		a[i]=read();
	}
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs(1);get(1);
	int ans=inf;
	for(int i=2;i<=n;i++){
		if(a[fa[i]]>=a[i])ans=min(ans,max(d[i],b[i])+max(b[i]+a[i]-a[fa[i]],d[i])+a[fa[i]]);
	}
	for(int i=1;i<=n;i++){
		ans=min(ans,max(b[i],d[i]+max(0ll,a[fa[i]]-a[i]))*2+a[i]);
	}
	for(int i=1;i<=n;i++)a[i]=-a[i],fa[i]=b[i]=d[i]=cmx[i]=0;
	dfs(1);get(1);
	for(int i=2;i<=n;i++){
		if(a[fa[i]]>=a[i])ans=min(ans,max(d[i],b[i])+max(b[i]+a[i]-a[fa[i]],d[i])+a[fa[i]]);
	}
	cout<<ans<<"\n";
}
signed main(){
	int t=1;
	t=read();
	while(t--)sl();
	return 0;
}
/*
一定是相邻的
这样起码候选只有n个了
特么的，假设我+和-不相邻我也可以延申过去啊
我是傻逼吗
 
你的变量是否是局部变量？递归之后改掉就不是一个值了？（可持久化）
*/
