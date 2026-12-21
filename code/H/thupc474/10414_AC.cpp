#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){int x=0;char f=1,ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();return x*f;}
const int N=2e6+10,INF=1e18;
vector<int>vc[N];
int a[N],f[N][5];
void dfs(int u,int fa){
	int mx2=-INF,mx3=-INF,x[2][2]={{-INF,-INF},{-INF,INF}},i[2][2]={{-1,-1},{-1,-1}};
	auto modify=[&](int val,int ni,int mx[],int id[])->void{
		if(mx[0]<val)
			mx[1]=mx[0],mx[0]=val,id[1]=id[0],id[0]=ni;
		else if(mx[1]<val)
			mx[1]=val,id[1]=ni;
		return;
	};
	for(auto v:vc[u])
		if(v!=fa){
			dfs(v,u);
			mx2=max(mx2,f[v][2]),mx3=max(mx3,f[v][3]),f[u][4]=max(f[u][4],f[v][4]);
			modify(f[v][0],v,x[0],i[0]),modify(f[v][1],v,x[1],i[1]);
		}
	f[u][0]=max(0ll,a[fa]-a[u])+max(0ll,x[0][0]);
	f[u][1]=max(0ll,a[u]-a[fa])+max(0ll,x[1][0]);
	int v1=(i[0][1]==-1?-INF:x[0][0]+x[0][1]),v2=(i[1][1]==-1?-INF:x[1][0]+x[1][1]);
	f[u][2]=(max(v1,mx2)==-INF?-INF:a[fa]-a[u]+max(v1,mx2));
	f[u][3]=(max(v2,mx3)==-INF?-INF:a[u]-a[fa]+max(v2,mx3));
	for(int p=0;p<=1;++p)
		for(int q=0;q<=1;++q)
			if(i[0][p]!=-1&&i[1][q]!=-1&&i[0][p]!=i[1][q])
				f[u][4]=max(f[u][4],x[0][p]+x[1][q]);
	return;
}
void solve(){
	int n=read();
	for(int i=1;i<=n;++i){
		a[i]=read(),vc[i].clear();
		f[i][0]=f[i][1]=0,f[i][2]=f[i][3]=f[i][4]=-INF;
	}
	for(int i=1;i<n;++i){
		int u=read(),v=read();
		vc[u].push_back(v),vc[v].push_back(u);
	}
	dfs(1,0);
	printf("%lld\n",max({0ll,f[1][0],f[1][1],f[1][2],f[1][3],f[1][4]}));
	return;
}
signed main(){
	int T=read();
	while(T--)
		solve();
	return 0;
}