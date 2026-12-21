#include <bits/stdc++.h>
#ifdef bfp
#define log(...) fprintf(stderr,__VA_ARGS__)
#else
#define log(...) void(0)
#define endl '\n'
#endif
using namespace std;
using ll=long long;
using lf=long double;
using ull=unsigned long long;
const int N=3e5+10;
const int INF=1e9+10;
struct edge{
	int t,id;
};
int n,m,u[N<<1],v[N<<1],w[N<<1];
int S,q,T,tg[N];
int ve[N<<1],d[N];
vector<edge>e[N],re[N];
void dfss(int x){
	tg[x]|=1;
	for(edge i:e[x])if(!(tg[i.t]&1))dfss(i.t);
}
void dfst(int x){
	tg[x]|=2;
	for(edge i:re[x])if(!(tg[i.t]&2))dfst(i.t);
}
int fa[N];
bool cmp(int x,int y){
	return w[x]>w[y];
}
int getf(int x){
	return fa[x]==x?x:(fa[x]=getf(fa[x]));
}
int main(){
	cin.tie(0)->sync_with_stdio(0);
	#ifdef bfp
	freopen("G.in","r",stdin);
	#endif
	cin>>n>>m;
	for(int i=1;i<=m;++i){
		cin>>u[i]>>v[i]>>w[i];
		e[u[i]].push_back((edge){v[i],i});
		re[v[i]].push_back((edge){u[i],i});
	}
	cin>>S>>q;
	T=++n;
	for(int i=1;i<=q;++i){
		++m;
		cin>>u[m];
		v[m]=n;
		w[m]=INF;
		e[u[m]].push_back((edge){v[m],m});
		re[v[m]].push_back((edge){u[m],m});
	}
	dfss(S);
	dfst(T);
	int cn=0,cm=0;
	for(int i=1;i<=n;++i){
		cn+=(tg[i]==3);
	}
	ll ans=0;
	for(int i=1;i<=m;++i)if((tg[u[i]]&tg[v[i]])==3){
		++cm;
		++d[u[i]];
		++d[v[i]];
		ve[cm]=i;
		ans+=w[i];
	}
	//rank=cn-1
	sort(ve+1,ve+cm+1,cmp);
	for(int i=1;i<=n;++i)fa[i]=i;
	for(int i=1;i<=cm;++i){
		int x=u[ve[i]],y=v[ve[i]];
		log("(%d,%d,%d)\n",x,y,w[ve[i]]);
		if(getf(x)!=getf(y)){
			ans-=w[ve[i]];
			fa[fa[x]]=fa[y];
		}
	}
	cout<<ans<<"\n";
	return 0;
}