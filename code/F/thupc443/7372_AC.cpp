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
const int N=200099,W=60,H=38;
int T,n; ll a[N]={};
map<ll,pair<int,int>> mp;
vector<int> id[H][W]={};
vector<vector<int>> ans;
int lim[W]={};
ll gcd(ll n,ll m) { if(!n||!m) return n|m; ll r=n%m; while(r) n=m,m=r,r=n%m; return m; }
int min(int a,int b,int c) { return min(min(a,b),c); }
int main()
{
	// usefile("F");
	int i,j;
	for(i=0;i<H;++i) {
		ll x=1;
		for(j=0;j<i;++j) x*=3;
		for(j=0;x<=1000000000000000000ll;++j,x*=2)
			mp[x]=make_pair(i,j);
	}
	read(T);
	while(T--) {
		read(n);
		for(i=1;i<=n;++i) read(a[i]);
		ll d=0;
		for(i=1;i<=n;++i) d=gcd(d,a[i]);
		for(i=1;i<=n;++i) a[i]/=d;
		ans.clear();
		for(i=0;i<H;++i) for(j=0;j<W;++j) id[i][j].clear();
		for(i=1;i<=n;++i)
			if(!mp.count(a[i])) break;
			else {
				auto [x,y]=mp[a[i]];
				id[x][y].push_back(i);
			}
		if(i<=n) { printf("No\n"); continue; }
		ll sum=0;
		for(i=1;i<=n;++i) sum+=a[i];
		if(!mp.count(sum)) { printf("No\n"); continue; }
		auto [X,Y]=mp[sum]; bool ok=true;
		for(i=0;i<X&&ok;++i) {
			for(j=Y;j>=0&&ok;--j) {
				int k,ii;
				ll need=(3-int(id[i][j].size())%3)%3;
				memset(lim,0,(j+1)*sizeof(lim[0]));
				for(k=j-1;k>=0&&need<=n;--k) {
					need<<=1;
					lim[k]=min<int>(need,int(id[i][k].size()));
					need-=lim[k];
				}
				if(need) { ok=false; break; }
				for(k=0;k<j;++k) {
					vector<int> ID;
					ID.reserve(lim[k]);
					for(ii=0;ii<lim[k];++ii) {
						ID.push_back(id[i][k].back());
						id[i][k].pop_back();
					}
					lim[k+1]+=lim[k]>>1;
					for(ii=1;ii<int(ID.size());ii+=2) {
						ans.push_back(vector<int>{ID[ii-1],ID[ii]});
						id[i][k+1].push_back(min(ID[ii-1],ID[ii]));
					}
				}
			}
			for(j=0;j<=Y&&ok;++j) {
				int ii;
				for(ii=2;ii<int(id[i][j].size());ii+=3) {
					ans.push_back(vector<int>{id[i][j][ii-2],id[i][j][ii-1],id[i][j][ii]});
					id[i+1][j].push_back(min(id[i][j][ii-2],id[i][j][ii-1],id[i][j][ii]));
				}
				id[i][j].clear();
			}
		}
		for(j=0;j<Y&&ok;++j) {
			int ii;
			for(ii=1;ii<int(id[X][j].size());ii+=2) {
				ans.push_back(vector<int>{id[X][j][ii-1],id[X][j][ii]});
				id[X][j+1].push_back(min(id[X][j][ii-1],id[X][j][ii]));
			}
			id[X][j].clear();
		}
		if(!ok) { printf("No\n"); continue; }
		printf("Yes\n%d\n",int(ans.size()));
		for(auto v:ans) { printf("%d",int(v.size())); for(auto vv:v) printf(" %d",vv); printf("\n"); }
	}
	return 0;
}
/* https://www.luogu.com.cn/article/rnytv9et */