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
	int mx=0,mn1=0,mn2=0,mn3=0,p1=0,p2=0,mm1=0,mm2=0;
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==f) continue;
		mx=max(mx,dmx[v]-dmx[x]);
		mx=max(mx,pmx[v]-pmx[x]);
		if(dmx[v]-dmx[x]>mn1){
			mn3=mn2;
			mn2=mn1;
			mn1=dmx[v]-dmx[x];
			p2=p1;
			p1=v;
		}
		else if(dmx[v]-dmx[x]>mn2){
			mn3=mn2;
			mn2=dmx[v]-dmx[x];
			p2=v;
		}
		else if(dmx[v]-dmx[x]>mn3){
			mn3=dmx[v]-dmx[x];
		}
		if(pmx[v]-pmx[x]>mn1){
			mn3=mn2;
			mn2=mn1;
			mn1=pmx[v]-pmx[x];
			p2=p1;
			p1=v;
		}
		else if(pmx[v]-pmx[x]>mn2){
			mn3=mn2;
			mn2=pmx[v]-pmx[x];
			p2=v;
		}
		else if(pmx[v]-pmx[x]>mn3){
			mn3=pmx[v]-pmx[x];
		}
		if(dmn[v]-dmn[x]>mm1){
			mm2=mm1;
			mm1=dmn[v]-dmn[x];
		}
		else if(dmn[v]-dmn[x]>mm2){
			mm2=dmn[v]-dmn[x];
		}
		if(pmn[v]-pmn[x]>mm1){
			mm2=mm1;
			mm1=pmn[v]-pmn[x];
		}
		else if(pmn[v]-pmn[x]>mm2){
			mm2=pmn[v]-pmn[x];
		}
	}
	pmx[x]+=mx;
	dmx[x]+=mx;
	int o=mm2;
	if(p2!=p1) o=max(o,mn2);
	else       o=max(o,mn3);
//	cout<<x<<" "<<o<<" "<<mm1<<" "<<mm2<<"\n";
	pmn[x]+=o;
	dmn[x]+=o;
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
4
-1 2 -2 -2 
1 2
2 3
2 4
*/