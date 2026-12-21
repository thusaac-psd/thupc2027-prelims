#include<algorithm>
#include<iostream>
#include<assert.h>
#include<numeric>
#include<cstring>
#include<vector>
#include<cstdio>
#include<bitset>
#include<queue>
#include<ctime>
#include<cmath>
#include<set>
#include<map>
#define infile(filename) freopen(filename".in","r",stdin)
#define outfile(filename) freopen(filename".out","w",stdout)
#define usefile(filename) infile(filename),outfile(filename)
using namespace std; typedef long long ll; typedef unsigned long long ull; typedef __int128 I;
namespace IO {
	const int BUF=1<<20; static char ch[BUF]={},out[BUF]={},*l=ch,*r=ch,*o=out;
#define FASTIO
#ifdef FASTIO
	inline char gc() { return (l==r&&(r=(l=ch)+fread(ch,1,BUF,stdin),l==r))?EOF:*l++; }
#else
	inline char gc() { return getchar(); }
#endif
	inline void flush() { fwrite(out,1,o-out,stdout),o=out; }
	inline void putc(char ch) { if(o==out+BUF) flush(); *o++=ch; }
	struct flusher{~flusher(){flush();}}_;
}; using IO::gc; using IO::putc;
template <typename T> void read(T &a) { static char fushu,ch; a=fushu=0; do ch=gc(); while(ch!='-'&&(ch<48||ch>57)); if(ch=='-') ch=gc(),fushu=1; do a=(a<<1)+(a<<3)+(ch^48),ch=gc(); while(ch>47&&ch<58); if(fushu) a=-a; }
template <typename T,typename ...Args> void read(T &a,Args &...args) { read(a),read(args...); }
template <typename T> void write(T a) { static char que[114]={},*p=que; if(!a) putc(48); if(a<0) putc('-'),a=-a; while(a) *p++=(a%10)^48,a/=10; while(p!=que) putc(*--p); putc(32); }
template <typename T,typename ...Args> void write(T a,Args ...args) { write(a),write(args...); }
template <typename T> void ckmax(T &a,T b) { if(a<b) a=b; }
template <typename T> void ckmin(T &a,T b) { if(b<a) a=b; }
const int N=2009,moder=1e9+7;
int add(int x,int y) { return x+y>=moder?x+y-moder:x+y; } int Add(int &x,int y) { return x=x+y>=moder?x+y-moder:x+y; }
int sub(int x,int y) { return x<y?x-y+moder:x-y; } int Sub(int &x,int y) { return x=x<y?x-y+moder:x-y; }
int kuai(int a,int b) { ull rey=1,temp=a; for(;b;b>>=1) { if(b&1) rey=rey*temp%moder; temp=temp*temp%moder; } return rey; }
#define DEBUG if(0)
int T,n,K,a[N]={},p[N]={},ans=0,pow2[N]={}; vector<int> G[N];
int dep[N]={},fa[N]={},dfn[N]={},tdfn=0,d[N]={},sz[N]={}; bool ok[N]={},on[N]={},tmp[N]={};
int zhan[N]={},mul=1; vector<int> pos[N];
void dfs(int x) {
	d[dfn[x]=++tdfn]=x,sz[x]=1;
	for(auto y:G[x]) if(y!=fa[x])
		dep[y]=dep[x]+1,fa[y]=x,dfs(y),sz[x]+=sz[y];
	return ;
}
int calc(int d,int l,int r) {
	if(d>n) return 0;
	auto it1=lower_bound(pos[d].begin(),pos[d].end(),l);
	auto it2=upper_bound(pos[d].begin(),pos[d].end(),r);
	return it2-it1;
}
bool has(int d,int l,int r) {
	if(d>n) return 0;
	auto it1=lower_bound(pos[d].begin(),pos[d].end(),l);
	return it1!=pos[d].end()&&(*it1)<=r;
}
void dfs2(int x) {
	zhan[dep[x]]=x;
	int oldmul=mul;
	if(dep[x]&&dep[x]>=K/2) {
		if(!K) {
			if(on[dfn[x]]) Add(ans,mul);
		} else {
			int tot=1,v;
			for(auto y:G[x]) if(y!=fa[x]) {
				v=calc(dep[x]+K/2,dfn[y],dfn[y]+sz[y]-1);
				tot=(ull)tot*(v+1)%moder;
			}
			Sub(tot,1);
			Add(ans,(ull)mul*tot%moder);
		}
	}
	if(K==0) {
		for(auto y:G[x]) if(y!=fa[x]) {
			if(dep[x]&&on[dfn[x]]) mul=mul*2ull%moder;
			dfs2(y);
			mul=oldmul;
		}
	} else {
		int tot=1;
		for(auto y:G[x]) if(y!=fa[x]) {
			tmp[y]=calc(dep[x]+K/2,dfn[y],dfn[y]+sz[y]-1);
			tot=(ull)tot*(tmp[y]+1)%moder;
		}
		for(auto y:G[x]) if(y!=fa[x]) {
			mul=(ull)mul*tot%moder*kuai(tmp[y]+1,moder-2)%moder;
			dfs2(y);
			mul=oldmul;
		}
	}
	return ;
}
int main()
{
	// usefile("L");
	int i,j,x,y;
	for(i=pow2[0]=1;i<N;++i) pow2[i]=add(pow2[i-1],pow2[i-1]);
	read(T);
	while(T--) {
		read(n,K),ans=0;
		for(i=1;i<=n;++i) G[i].clear();
		for(i=1;i<n;++i) read(x,y),G[x].push_back(y),G[y].push_back(x);
		for(i=1;i<=n;++i) read(a[i]);
		if(K>0||K<0&&((-K)%2==1)) {
			ans=n;
			for(i=1;i<=n;++i) {
				fa[i]=dep[i]=tdfn=0,dfs(i);
				for(j=i+1;j<=n;++j)
					ans+=abs(a[i]-a[j])==dep[j]+K;
			}
			printf("%d\n",ans);
			continue;
		}
		K=-K;
		memset(ok,0,(n+1));
		iota(p+1,p+1+n,1);
		sort(p+1,p+1+n,[&](int x,int y){return a[x]>a[y];});
		ans=n;
		for(i=1;i<=n;++i) {
			x=p[i];
			fa[x]=dep[x]=tdfn=0,dfs(x);
			for(j=0;j<=n;++j) pos[j].clear();
			DEBUG { printf("i=%d x=%d\n",i,x); }
			DEBUG { printf("dep: "); for(j=1;j<=n;++j) printf("%d ",dep[j]); printf("\n"); }
			memset(on,0,(n+1));
			for(j=1;j<=n;++j) {
				y=d[j];
				if(ok[y]&&dep[y]>=K&&a[y]==a[x]+dep[y]-K)
					on[j]=true,pos[dep[y]].push_back(j);
			}
			DEBUG { printf("on: "); for(j=1;j<=n;++j) if(on[j]) printf("%d ",d[j]); printf("\n"); }
			mul=1,dfs2(x);
			ok[x]=true;
			DEBUG { printf("ans=%d\n\n",ans); }
		}
		printf("%d\n",ans);
	}
	return 0;
}
/* https://www.luogu.com.cn/article/rnytv9et */