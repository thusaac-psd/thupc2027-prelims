#include<bits/stdc++.h>
using namespace std;bool Mbe;
namespace MAOJUN{

typedef long long ll;
#define eb emplace_back
const int N=1e6+5,inf=INT_MAX;
int n,m,s;

int dx,eu[N],ev[N],od[N],ew[N];
vector<int>G[N];
inline void link(int u,int v,int w){
	dx++;eu[dx]=u;ev[dx]=v;ew[dx]=w;G[u].eb(dx);
}
int dc,dn[N],lw[N],tp,sk[N],cl[N];bool is[N];
void tj(int u){
	lw[u]=dn[u]=++dc;is[sk[++tp]=u]=1;
	for(int i:G[u])
		if(int v=ev[i];!dn[v]){tj(v);lw[u]=min(lw[u],lw[v]);}
		else if(is[v])lw[u]=min(lw[u],dn[v]);
	if(dn[u]==lw[u]){
		while(is[u]){int v=sk[tp--];cl[v]=u;is[v]=0;}
	}
}
int ds[N];
inline int fd(int x){for(;x^ds[x];x=ds[x]=ds[ds[x]]);return x;}
inline void main(){
	scanf("%d%d",&n,&m);
	for(int u,v,w;m--;){
		scanf("%d%d%d",&u,&v,&w);
		link(u,v,w);
	}
	int s,l;
	scanf("%d%d",&s,&l);
	link(0,s,0);
	for(int t;l--;){scanf("%d",&t);link(t,0,inf);}
	for(int i=0;i<=n;i++)if(!dn[i])tj(i);
	vector<tuple<int,int,int>>E;
	for(int i=1;i<=dx;i++)if(cl[eu[i]]==cl[s]&&cl[ev[i]]==cl[s])
		E.eb(eu[i],ev[i],ew[i]);
	dx=0;
	for(auto[u,v,w]:E)link(u,v,w);
	iota(od+1,od+dx+1,1);
	sort(od+1,od+dx+1,[&](int i,int j){return ew[i]>ew[j];});
	iota(ds,ds+n+1,0);
	long long Tr=0;
	for(int o=1;o<=dx;o++){
		int i=od[o];
		int u=eu[i],v=ev[i],w=ew[i];
		if(fd(u)==fd(v))continue;
		ds[fd(u)]=fd(v);
		Tr+=w;
	}
	printf("%lld\n",accumulate(ew+1,ew+dx+1,0ll)-Tr);
}

}bool Med;int main(){
#ifdef IO
	freopen("G4.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#endif
	MAOJUN::main();
	return 0;
}