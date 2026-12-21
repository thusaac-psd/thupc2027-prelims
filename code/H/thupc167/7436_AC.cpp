#include<bits/stdc++.h>
constexpr int rSiz=1<<21;
char rBuf[rSiz],*p1=rBuf,*p2=rBuf;
#define gc() (p1==p2&&(p2=(p1=rBuf)+fread(rBuf,1,rSiz,stdin),p1==p2)?EOF:*p1++)
template<class T>void rd(T&x){
	char ch=gc();bool o=0;
	for(;ch<'0'||ch>'9';ch=gc())
		if(ch=='-')o=1;
	for(x=0;ch>='0'&&ch<='9';ch=gc())
		x=(x<<1)+(x<<3)+(ch^48);
	if(o)x=-x;
}
constexpr int _=2e6+5;
int n,a[_];
std::basic_string<int>e[_];
long long f[_],g[_],ans;
void dfs(int u,int fa){
	f[u]=std::max(0-a[u],0);
	g[u]=std::max(a[u]-0,0);
	long long vf=-1,vg=-1;
	for(int v:e[u])if(v^fa){
		dfs(v,u);
		if(~vf){
			ans=std::max(ans,vf+std::max(a[u]-a[v],0)+g[v]);
			ans=std::max(ans,f[v]+std::max(a[v]-a[u],0)+vg);
		}
		vf=std::max(vf,f[v]+std::max(a[v]-a[u],0));
		vg=std::max(vg,std::max(a[u]-a[v],0)+g[v]);
	}
	f[u]=std::max(f[u],vf);
	g[u]=std::max(g[u],vg);
	ans=std::max(ans,std::max(vf,vg));
	// printf("%d %lld %lld\n",u,f[u],g[u]);
}
void Diving1(){
	rd(n);
	for(int i=1;i<=n;++i)rd(a[i]);
	for(int i=1;i<=n;++i)e[i].clear();
	for(int i=1,u,v;i<n;++i)rd(u),rd(v),e[u]+=v,e[v]+=u;
	ans=std::abs(a[1]);
	dfs(1,0);
	printf("%lld\n",ans);
}
int main(){
	int T;rd(T);
	for(;T;--T)Diving1();
}