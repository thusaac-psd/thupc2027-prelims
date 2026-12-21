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
const int N=2010;
const int mod=1e9+7;
int T,n,K,u,v,a[N],ans;
int dis[N][N];
int mn,mi,d2,ar[N],sz,dn[N],ds[N];
vector<int>e[N];
void GetDis(int* d,int x,int fa){
	for(int i:e[x])if(i!=fa){
		d[i]=d[x]+1;
		GetDis(d,i,x);
	}
}
void Add(int&x,ll y){
	x=(x+y)%mod;
}
void Add(int&x,int y){
	(x+=y)>=mod?x-=mod:0;
}
void solve1(int x,int fa,int dep){
	dn[x]=ds[x]=0;
	ar[++sz]=x;
	if(a[x]>mn||(a[x]==mn&&x>mi)){
		if(sz>=d2&&dep+K==a[x]-mn){
			++dn[ar[sz-d2+1]];
			log("%d -> %d\n",x,ar[sz-d2+1]);
		}
	}
	int s2=0;
	for(int i:e[x])if(i!=fa){
		solve1(i,x,dep+1);
		Add(ds[x],ll(ds[x]+1)*dn[i]);
		Add(ds[x],ll(s2+1)*ds[i]);
		Add(s2,ll(s2+1)*dn[i]);
	}
	log("in %d=%d\n",x,ds[x]);
	--sz;
}
void solve2(int x,int fa,int v,int s){
	if(a[x]==v){
		Add(ans,s);
		Add(s,s);
	}
	log("Solve2 %d %d %d %d\n",x,fa,v,s);
	for(int i:e[x])if(i!=fa)solve2(i,x,v+1,s);
}
int main(){
	cin.tie(0)->sync_with_stdio(0);
	#ifdef bfp
	freopen("L.in","r",stdin);
	#endif
	cin>>T;
	while(T--){
		log("--------T=%d\n",T);
		cin>>n>>K;
		for(int i=1;i<=n;++i){
			vector<int>().swap(e[i]);
		}
		for(int i=1;i<n;++i){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for(int i=1;i<=n;++i)cin>>a[i];
		for(int i=1;i<=n;++i){
			dis[i][i]=0;
			GetDis(dis[i],i,0);
		}
		ans=0;
		if(K<0){
			ans=n;
			if(!(K&1)){
				d2=(-K)/2;
				for(int i=1;i<=n;++i){
					log("---mn=%d:\n",i);
					mn=a[i],mi=i;
					for(int j:e[i]){
						sz=0;
						solve1(j,i,1);
						Add(ans,ds[j]);
					}
				}
			}else{
				for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j){
					if(abs(a[i]-a[j])==dis[i][j]+K)++ans;
				}
			}
		}else if(K>0){
			ans=n;
			for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j){
				if(abs(a[i]-a[j])==dis[i][j]+K)++ans;
			}
		}else{
			for(int i=1;i<=n;++i){
				log("i=%d\n",i);
				++ans;
				for(int j:e[i])solve2(j,i,a[i]+1,1);
			}
		}
		cout<<ans<<"\n";
	}
	return 0;
}
/*
4 5 11 12 mi=12
4 5 11 mi=5
4 5 12 mi=12
4 11 12 mi=12
5 11 12 mi=12
*/