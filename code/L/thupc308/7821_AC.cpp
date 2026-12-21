#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
using namespace std;bool Mbe;
typedef long long ll;typedef unsigned __int128 u128;
const int P=1e9+7;const u128 brt=((u128)1<<64)/P;
inline int Mod(ll x){x-=(x*brt>>64)*P;return x<P?x:x-P;}
struct mit{
	int x;mit():x(0){}mit(int x):x(x){}
	operator int()const{return x;}
	mit operator+(int y)const{y+=x;return y<P?y:y-P;}
	mit operator-(int y)const{y=x-y;return y<0?y+P:y;}
	mit operator*(int y)const{return Mod((ll)x*y);}
	void operator+=(int y){x+=y;x>=P&&(x-=P);}
	void operator-=(int y){x-=y;x+=x>>31&P;}
	void operator*=(int y){x=Mod((ll)x*y);}
};
const int N=1e5;
mit Iv[N],Fc[N],IF[N];
inline mit C(int n,int m){return n<m||m<0?mit(0):Fc[n]*IF[m]*IF[n-m];}
struct IIT{IIT(){
	Iv[1]=1;for(int i=2;i<N;i++)Iv[i]=Iv[P%i]*(P-P/i);
	Fc[0]=1;for(int i=1;i<N;i++)Fc[i]=Fc[i-1]*i;
	IF[0]=1;for(int i=1;i<N;i++)IF[i]=IF[i-1]*Iv[i];
}}iit;
inline mit ksm(mit x,int y=P-2){mit r=1;for(;y;y>>=1,x*=x)if(y&1)r*=x;return r;}
inline mit sgn(int x){return x&1?P-1:1;}
namespace MAOJUN{

typedef vector<int> vi;
#define eb emplace_back
#define RG(x) x.begin(),x.end()
const int N=2005,i2=P+1>>1;
int n,k,a[N];
const int E=N<<1;
int tt,hd[N],to[E],ns[E];
inline void Add(int u,int v){to[++tt]=v;ns[tt]=hd[u];hd[u]=tt;}
#define go(ck) for(int i=hd[u];i;i=ns[i])if(int v=to[i];ck)

int fa[N],dc,dn[N],bk[N],dp[N],lg[N],st[20][N];
void df0(int u,int f){
	dp[u]=dp[f]+1;fa[u]=f;bk[dn[u]=++dc]=u;st[0][dc]=dn[f];
	go(v^f)df0(v,u);
}
inline int LCA(int u,int v){
	if(u==v)return u;u=dn[u];v=dn[v];if(u>v)swap(u,v);
	int k=lg[v-u];return bk[min(st[k][u+1],st[k][v-(1<<k)+1])];
}
inline int DIS(int u,int v){return dp[u]+dp[v]-dp[LCA(u,v)]*2;}
namespace SLV1{

int fa[N],tp,sk[N],d[N];
mit f[N],g[N];

__gnu_pbds::cc_hash_table<int,mit>A,B;
void dfs(int u,int fa){
	d[u]=d[fa]+1;
	f[u]+=A[a[u]+d[u]];
	g[u]+=B[a[u]-d[u]];
	sk[++tp]=u;
	A[a[u]+d[u]]+=f[u];
	B[a[u]-d[u]]+=g[u];
	go(v^fa)dfs(v,u);
	A[a[u]+d[u]]-=f[u];
	B[a[u]-d[u]]-=g[u];
	tp--;
}
inline int slv(){
	mit s0=0;
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)
		s0+=abs(a[i]-a[j])==DIS(i,j)+k;
	mit as=0;
	for(int u=1;u<=n;u++){
		memset(f+1,0,n<<2);f[u]=1;
		memset(g+1,0,n<<2);g[u]=1;
		A.clear();B.clear();
		dfs(u,0);
		as+=accumulate(f+1,f+n+1,mit(0));
		as+=accumulate(g+1,g+n+1,mit(0));
	}
	return as*i2;
}

}	// k=0
namespace SLV2{

bool ok[N];
int d,ct[N],tp,sk[N];
mit dp[N];
void dfs(int u,int f){
	sk[++tp]=u;
	if(ok[u])ct[sk[tp-d+1]]++;
	mit vl=1,sm=0;
	go(v^f)dfs(v,u),vl*=ct[v]+1,sm+=ct[v];
	dp[u]=vl-1;
	go(v^f)dp[u]+=dp[v]*vl*Iv[ct[v]+1];
	tp--;
}
inline int slv(){
	d=-k/2;
	mit As=0;
	for(int u=1;u<=n;u++){
		for(int i=1;i<=n;i++)
			ok[i]=(a[i]<a[u]||a[i]==a[u]&&i<u)&&a[i]==a[u]-DIS(u,i)-k;
		memset(dp+1,0,n<<2);memset(ct+1,0,n<<2);
		dfs(u,0);
		As+=dp[u];
		// printf("%d %d\n",u,dp[u]);
	}
	return As;
}

}	// |S|>=3
inline int slv(){
	scanf("%d%d",&n,&k);
	tt=0;memset(hd+1,0,n<<2);
	for(int i=1,u,v;i<n;i++){scanf("%d%d",&u,&v);Add(u,v);Add(v,u);}
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	dc=0;df0(1,0);
	for(int k=1;1<<k<=n;k++)for(int i=1;i+(1<<k)-1<=n;i++)
		st[k][i]=min(st[k-1][i],st[k-1][i+(1<<k-1)]);
	if(k==0)return SLV1::slv();
	mit as=n;
	if(k<0&&k%2==0)as+=SLV2::slv();
	else for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)
		as+=abs(a[i]-a[j])==DIS(i,j)+k;
	return as;
}
inline void main(){
	for(int i=2;i<N;i++)lg[i]=lg[i>>1]+1;
	int T;scanf("%d",&T);while(T--)printf("%d\n",slv());
}

}bool Med;int main(){
#ifdef IO
	freopen("L4.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#endif
	MAOJUN::main();
	return 0;
}