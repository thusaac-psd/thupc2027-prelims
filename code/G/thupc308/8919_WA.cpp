#include<bits/stdc++.h>
using namespace std;bool Mbe;
namespace MAOJUN{

typedef long long ll;
typedef vector<int> vi;
#define eb emplace_back
#define RG(x) x.begin(),x.end()
const int N=3e5+5;const ll inf=1e15;
int n,m,s;

const int E=6e5+5;
int dx,eu[E],ev[E],od[E];ll ew[E];
vi G[N];int ct[N];bool iq[N],mk[E];
inline void link(int u,int v,ll w){
	dx++;
	eu[dx]=u;ev[dx]=v;ew[dx]=w;
	G[u].eb(dx);
	G[v].eb(dx);
}
queue<int>Q;
inline void mark(int e){
	mk[e]=1;
	for(int u:{eu[e],ev[e]}){
		if(++ct[u]==G[u].size()-1)Q.emplace(u);
	}
}
inline void flush(){
	while(!Q.empty()){
		int u=Q.front();Q.pop();
		if(ct[u]!=G[u].size()-1)continue;
		for(int i:G[u])if(!mk[i])mark(i);
	}
}
inline void main(){
	scanf("%d%d",&n,&m);
	for(int u,v,w;m--;){
		scanf("%d%d%d",&u,&v,&w);
		link(u,v,w);
	}
	int s,l;
	scanf("%d%d",&s,&l);
	link(0,s,0);
	for(int t;l--;){
		scanf("%d",&t);
		link(t,0,inf);
	}
	iota(od+1,od+dx+1,1);
	sort(od+1,od+dx+1,[&](int i,int j){return ew[i]<ew[j];});
	for(int i=0;i<=n;i++)if(G[i].size()==1)Q.emplace(i);
	flush();
	ll cost=0;
	for(int o=1;o<=dx;o++){
		int e=od[o];
		if(mk[e])continue;
		cost+=ew[e];
		mark(e);
		flush();
	}
	printf("%lld\n",cost);
}

}bool Med;int main(){
#ifdef IO
	freopen("G3.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#endif
	MAOJUN::main();
	return 0;
}