#include<bits/stdc++.h>
using namespace std;bool Mbe;
namespace MAOJUN{

typedef long long ll;
typedef vector<int> vi;
#define eb emplace_back
#define RG(x) x.begin(),x.end()
const int N=2e5+5;
int n,x[N],y[N];ll a[N];

const int K2=64,K3=40;
int c[K2][K3],b[K2][K3];vi v[K2][K3];
inline bool slv(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
	ll A=accumulate(a+1,a+n+1,0ll);
	for(int i=1;i<=n;i++){
		if(A%a[i])return 0;
		ll b=A/a[i];
		x[i]=y[i]=0;
		for(;b%2==0;b/=2)x[i]++;
		for(;b%3==0;b/=3)y[i]++;
		if(b>1)return 0;
	}
	for(int x=0;x<K2;x++)for(int y=0;y<K3;y++)v[x][y].clear();
	for(int i=1;i<=n;i++)v[x[i]][y[i]].eb(i);
	for(int x=0;x<K2;x++)for(int y=0;y<K3;y++)
		b[x][y]=0,c[x][y]=v[x][y].size();
	// for(int i=1;i<=n;i++)printf("(%d,%d)",x[i],y[i]);puts("");
	// for(int x=0;x<=3;x++,puts(""))for(int y=0;y<=3;y++)
	// 	printf("%d ",c[x][y]);
	// puts("ok");fflush(stdout);
	for(int x=K2-1;x;x--){
		ll w=0;
		for(int y=0;y<K3;y++){
			if(w>n)return 0;
			// if(w)printf("w=%lld\n",w);
			// if(c[x][y])printf("c(%d,%d)=%d\n",x,y,c[x][y]),fflush(stdout);
			b[x][y]=w;
			if(c[x][y]<=w)w=(w-c[x][y])*3;
			else{
				int t=c[x][y]-w;
				if(t&1){w=3;t++;}
				else w=0;
				if(t){
					assert(t%2==0);
					c[x-1][y]+=t/2;
				}
			}
		}
		if(w)return 0;
	}
	for(int y=K3-1;y;y--){
		// printf("c(%d,%d)=%d\n",0,y,c[0][y]);fflush(stdout);
		if(c[0][y]%3)return 0;
		b[0][y]=c[0][y];
		c[0][y-1]+=c[0][y]/3;
	}
	for(int x=0;x<K2;x++)for(int y=0;y<K3;y++)
		c[x][y]=v[x][y].size();
	// puts("");
	// for(int x=0;x<=2;x++,puts(""))for(int y=0;y<=2;y++)
	// 	printf("%d ",b[x][y]);
	// fflush(stdout);
	vector<tuple<int,int,int>>as;
	for(int x=K2-1;~x;x--)
		for(int y=K3-1;~y;y--)if(x||y){
			assert(b[x][y]%3==0&&(c[x][y]-b[x][y])%2==0);
			int A=b[x][y]/3,B=(c[x][y]-b[x][y])/2;
			while(A--){
				int p=v[x][y].back();v[x][y].pop_back();
				int q=v[x][y].back();v[x][y].pop_back();
				int r=v[x][y].back();v[x][y].pop_back();
				if(q>r)swap(q,r);if(p>q)swap(p,q);if(q>r)swap(q,r);
				as.eb(p,q,r);
				assert(y);
				v[x][y-1].eb(p);
				c[x][y-1]++;
			}
			while(B--){
				int p=v[x][y].back();v[x][y].pop_back();
				int q=v[x][y].back();v[x][y].pop_back();
				if(p>q)swap(p,q);
				as.eb(p,q,0);
				assert(x);
				v[x-1][y].eb(p);
				c[x-1][y]++;
			}
		}
	assert(c[0][0]==1);
	printf("Yes\n%d\n",as.size());
	for(auto[x,y,z]:as)
		if(z)printf("3 %d %d %d\n",x,y,z);
		else printf("2 %d %d\n",x,y);
#ifdef TM
	fflush(stdout);
	static bool dl[N];
	memset(dl+1,0,n);
	for(auto[x,y,z]:as){
		if(z){
			assert(x<y&&y<z);
			assert(a[x]==a[y]&&a[y]==a[z]);
			dl[y]=dl[z]=1;
			a[x]*=3;
		}else{
			assert(x<y);
			assert(a[x]==a[y]);
			dl[y]=1;
			a[x]*=2;
		}
	}
	assert(!dl[1]);
	for(int i=2;i<=n;i++)assert(dl[i]);
#endif
	return 1;
}
inline void main(){
	int T;scanf("%d",&T);while(T--)if(!slv())puts("No");
}

}bool Med;int main(){
#ifdef IO
	freopen("F1.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#endif
	MAOJUN::main();
	return 0;
}