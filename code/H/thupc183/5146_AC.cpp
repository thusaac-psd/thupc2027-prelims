#include<bits/stdc++.h>
#define ci const int
#define ll long long
using namespace std;
int read(){
	char ch=getchar();int res=0,fl=1;
	while(ch<'0'||ch>'9')fl=ch=='-'?-1:1,ch=getchar();
	while(ch>='0'&&ch<='9')res=(res<<1)+(res<<3)+(ch^48),ch=getchar();
	return res*fl;
}
void out(ci x){
	if(x<0)putchar('-'),out(-x);
	else{
		if(x>9)out(x/10);
		putchar(x%10+48);
	}
}
ci N=2e6+5;const ll inf=1e18;
int n,a[N];ll ans;
vector<int>g[N];
void dfs(ci x,ci f,ll all){
	ans=max(ans,all+max(0,-a[x]));
	for(int y:g[x])
		if(y!=f)
			dfs(y,x,all+max(0,a[y]-a[x]));
}
ll up[N],dn[N];
struct node{
	ll v1,v2;
	int id1,id2;
	node(){v1=v2=id1=id2=0;}
	void ins(ll v,ci id){
		if(v>v1)v2=v1,id2=id1,v1=v,id1=id;
		else if(v>v2)v2=v,id2=id;
	}
};
void solve(ci x,ci f){
	up[x]=max(0,0-a[x]);
	dn[x]=max(0,a[x]-0);
	node u,d;
	u.ins(up[x],x);
	d.ins(dn[x],x);
	for(int y:g[x])
		if(y!=f){
			solve(y,x);
			up[y]+=max(0,a[y]-a[x]);
			dn[y]+=max(0,a[x]-a[y]);
			u.ins(up[y],y);
			d.ins(dn[y],y);
			up[x]=max(up[x],up[y]);
			dn[x]=max(dn[x],dn[y]);
			// up[x]=max(up[x],up[y]+max(0,a[y]-a[x]));
			// dn[x]=max(dn[x],dn[y]+max(0,a[x]-a[y]));
		}
	for(auto a:{0,1})for(auto b:{0,1}){
		ll va,vb,ida,idb;
		if(a==0)va=u.v1,ida=u.id1;
		else va=u.v2,ida=u.id2;
		if(b==0)vb=d.v1,idb=d.id1;
		else vb=d.v2,idb=d.id2;
		if(ida!=idb)ans=max(ans,va+vb);
	}
	// printf("x=%d up=%lld dn=%lld\n",x,up[x],dn[x]);
	// ans=max(ans,up[x]+dn[x]);
}
void Work(){
	n=read();
	for(int i=1;i<=n;++i)a[i]=read(),g[i].clear();
	for(int i=1,x,y;i<n;++i)
		x=read(),y=read(),
		g[x].push_back(y),
		g[y].push_back(x);
	ans=0;
	// for(int rt=1;rt<=n;++rt)
	// dfs(rt,0,max(a[rt],0));
	solve(1,0);
	printf("%lld\n",ans);
}
int main(){
	int T=read();
	while(T--)Work();
	return 0;
}