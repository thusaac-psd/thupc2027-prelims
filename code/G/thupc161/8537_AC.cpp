/* 
 * Author: $%U%$
 * Time: $%Y%$-$%M%$-$%D%$ $%h%$:$%m%$:$%s%$
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(ll i=(a);i<=(b);i++)
#define per(i,a,b) for(ll i=(a);i>=(b);i--)
#define re(i,a,b) for(ll i=(a);i<(b);i++)
#define pe(i,a,b) for(ll i=(a);i>(b);i--)
#define getchar()(p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
char buf[1<<21],*p1=buf,*p2=buf;
template <typename T>
inline void read(T& r) {
	r=0;bool w=0; char ch=getchar();
	while(ch<'0'||ch>'9') w=ch=='-'?1:0,ch=getchar();
	while(ch>='0'&&ch<='9') r=r*10+(ch^48), ch=getchar();
	r=w?-r:r;
}
template <typename T>
inline void readupp(T& r){
	r=0;
	char ch=getchar();
	while(ch>'Z'||ch<'A')ch=getchar();
	r=ch;
}
template <typename T>
inline void readlow(T& r){
	r=0;
	char ch=getchar();
	while(ch>'z'||ch<'a')ch=getchar();
	r=ch;
}
template <typename T>
inline void readdig(T& r){
	r=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	r=ch-'0';
}
template <typename T>
inline void readvisi(T& r){
	r=0;
	char ch=getchar();
	while(ch>126||ch<33)ch=getchar();
	r=ch;
}
template <typename T>
inline ll readlowstr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>'z'||ch<'a')ch=getchar();
	while(ch<='z'&&ch>='a')r[++n]=ch-'a',ch=getchar();
	return n;
}
template <typename T>
inline ll readuppstr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>'Z'||ch<'A')ch=getchar();
	while(ch<='Z'&&ch>='A')r[++n]=ch-'A',ch=getchar();
	return n;
}
template <typename T>
inline ll readdigstr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	while(ch<='9'&&ch>='0')r[++n]=ch-'0',ch=getchar();
	return n;
}
template <typename T>
inline ll readvisistr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>126||ch<33)ch=getchar();
	while(ch<=126&&ch>=33)r[++n]=ch,ch=getchar();
	return n;
}
const ll MOD=998244353;
ll gcd(ll A,ll B){return B?gcd(B,A%B):A;}
template<typename T>
void chkmax(T&A,T B){if(A<B)A=B;}
template<typename T>
void chkmin(T&A,T B){if(A>B)A=B;}
template<typename T>
T Madd(T A,T B){return A+B>=MOD?A+B-MOD:A+B;}
template<typename T>
T Msub(T A,T B){return A-B<0?A-B+MOD:A-B;}
template<typename T>
void MODed(T &A){A%=MOD;A+=(A<0?MOD:0);}
ll pw(ll A,ll B){
	ll res=1;
	while(B){
		if(B&1)res=res*A%MOD;
		A=A*A%MOD;
		B>>=1;
	}
	return res;
}
void _FILE(string s){
	freopen((s+".in").c_str(),"r",stdin);
	freopen((s+".out").c_str(),"w",stdout);
}
const ll N=300003,M=3003,INF=2000000000000000007ll;
ll n,m,x[N],y[N],w[N],ord[N],ans=0,s,l,q[N];
bool vst1[N],vst2[N];
vector<int> e[N],re[N];
void dfs1(ll u){
	vst1[u]=1;
	re(i,0,e[u].size())if(!vst1[e[u][i]])dfs1(e[u][i]);
}
void dfs2(ll u){
	vst2[u]=1;
	re(i,0,re[u].size())if(!vst2[re[u][i]])dfs2(re[u][i]);
}
bool cmp(const ll&A,const ll&B){
	return w[A]>w[B];
}
ll id[N];
ll find(ll x){return x==id[x]?x:id[x]=find(id[x]);}
void unite(ll x,ll y){id[find(x)]=find(y);}
int main(){
	read(n),read(m);
	rep(i,1,m)read(x[i]),read(y[i]),read(w[i]);
	read(s),read(l);
	rep(i,1,l)read(q[i]);
	rep(i,1,m)e[x[i]].push_back(y[i]),re[y[i]].push_back(x[i]);
	dfs1(s);
	rep(i,1,l)dfs2(q[i]);
	rep(i,1,m)ord[i]=i;
	sort(ord+1,ord+m+1,cmp);
	rep(i,1,m)if((vst1[x[i]]&&vst1[y[i]]&&vst2[x[i]]&&vst2[y[i]]))ans+=w[i];
	rep(i,1,n)id[i]=i;
	rep(i,2,l)unite(q[i],q[i-1]);
	rep(i,1,m)if((vst1[x[ord[i]]]&&vst1[y[ord[i]]]&&vst2[x[ord[i]]]&&vst2[y[ord[i]]])){
		if(find(x[ord[i]])!=find(y[ord[i]])){
			ans-=w[ord[i]];
			unite(x[ord[i]],y[ord[i]]);
		}
	}
	printf("%lld\n",ans);
	return 0;
}
