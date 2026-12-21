#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace ZheDaoTiShi{bool st;}
namespace ZaiJiaXieDe{
int T,n,a[2002000],head[2002000],tot;
struct{
	int to,nxt;
}e[4004000];
void add(int u,int v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
	return;
}
int pmn[2002000],pmx[2002000],dmn[2002000],dmx[2002000];
void dfs(int x,int f){
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v!=f) dfs(v,x);
	}
	if(a[x]>0) dmn[x]=dmx[x]= a[x];
	else       pmn[x]=pmx[x]=-a[x];
	int mx=0,mn1=0,mn2=0;
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		mx=max(mx,dmx[v]-dmx[x]);
		mx=max(mx,pmx[v]-pmx[x]);
		if(dmn[v]-dmn[x]>mn1){
			mn2=mn1;
			mn1=dmn[v]-dmn[x];
		}
		else if(dmn[v]-dmn[x]>mn2){
			mn2=dmn[v]-dmn[x];
		}
		if(pmn[v]-pmn[x]>mn1){
			mn2=mn1;
			mn1=pmn[v]-pmn[x];
		}
		else if(pmn[v]-pmn[x]>mn2){
			mn2=pmn[v]-pmn[x];
		}
	}
	pmx[x]+=mx;
	dmx[x]+=mx;
	pmn[x]+=mn2;
	dmn[x]+=mn2;
}
string main(){
	cin>>T;
	while(T--){
		tot=0;
		for(int i=1;i<=n;i++) head[i]=pmn[i]=pmx[i]=dmn[i]=dmx[i]=0;
		cin>>n;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		cout<<pmx[1]+dmn[1]<<"\n";
	}
	return "LEWISAK ÍâÅà¡ª¡ª´òÖ×Á³³äÅÖ×Ó";
}
}
namespace ZheDaoTiShi{bool ed;double kj(){return (&st-&ed)/1048576.0;}}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cerr<<ZaiJiaXieDe::main()<<"\nuseMB:"<<ZheDaoTiShi::kj();
}
/*
1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
*/