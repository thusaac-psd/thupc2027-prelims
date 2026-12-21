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
const int N=2000099; const ll inf=1e18;
bool ST;
int T,n; ll a[N]={},f[N][3][3]={},oldf[3][3]={};
vector<int> G[N];
void dfs(int x,int fa) {
	int l1,r1,l2,r2,l3,r3;
	f[x][0][0]=-a[x];
	f[x][1][1]=0;
	f[x][2][2]=a[x];
	for(auto y:G[x]) if(y!=fa) {
		dfs(y,x);
		memcpy(oldf,f[x],sizeof(oldf));
		memset(f[x],-63,sizeof(f[x]));
		for(l1=-1;l1<=1;++l1) for(r1=l1;r1<=1;++r1)
			for(l2=-1;l2<=1;++l2) for(r2=l2;r2<=1;++r2) {
				l3=l1+min(0,l2),r3=r1+max(0,r2);
				if(-1<=l3&&r3<=1)
					ckmax(f[x][l3+1][r3+1],oldf[l1+1][r1+1]+f[y][l2+1][r2+1]);
			}
	}
	return ;
}
bool ED;
int main()
{
	// usefile("H");
	// cerr<<"Use "<<((&ED)-(&ST))/1048576.0<<endl;
	int i,x,y;
	read(T);
	while(T--) {
		read(n);
		for(i=1;i<=n;++i) read(a[i]);
		for(i=1;i<=n;++i) G[i].clear();
		for(i=1;i<n;++i) read(x,y),G[x].push_back(y),G[y].push_back(x);
		memset(f,-63,(n+1)*sizeof(f[0]));
		dfs(1,0);
		ll ans=-inf;
		for(x=0;x<=2;++x) for(y=0;y<=2;++y) ckmax(ans,f[1][x][y]);
		printf("%lld\n",ans);
	}
	return 0;
}