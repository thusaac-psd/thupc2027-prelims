#include<bits/stdc++.h>
using namespace std;
#define i128 __int128
#define ull unsigned long long
#define int long long
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define fd(i,r,l) for(int i=r;i>=l;i--)
#define sqrt __builtin_sqrt
#define pii pair<int,int>
#define pll pair<long long,long long>
#define pdd pair<double,double>
#define tiii tuple<int,int,int>
#define fi first
#define se second
#define mem(a,b) memset(a,b,sizeof a)
#define pb push_back
#define Gc() (iS==iT?(iT=(iS=ibuf)+fread(ibuf,1,__SIZE,stdin),(iS==iT?EOF:*iS++)):*iS++)
namespace io{const int __SIZE=(1<<21)+1;char ibuf[__SIZE],*iS,*iT,obuf[__SIZE],*oS=obuf,*oT=oS+__SIZE-1,__c,qu[55];int __f,qr,_eof;inline void flush(){fwrite(obuf,1,oS-obuf,stdout),oS=obuf;}inline void gc(char&x){x=Gc();}inline void pc(char x){*oS++=x;if(oS==oT)flush();}inline void pstr(const char*s){int __len=strlen(s);for(__f=0;__f<__len;++__f)pc(s[__f]);}inline void gstr(char *s){for(__c=Gc();__c<32||__c>126||__c==' ';)__c=Gc();for(;__c>31&&__c<127&&__c!=' '&&__c!='\n'&&__c!='\r';++s,__c=Gc())*s=__c;*s=0;}template<class I>inline bool gi(I&x){_eof=0;for(__f=1,__c=Gc();(__c<'0'||__c>'9')&&!_eof;__c=Gc()){if(__c=='-')__f=-1;_eof|=__c==EOF;}for(x=0;__c<='9'&&__c>='0'&&!_eof;__c=Gc())x=x*10+(__c&15),_eof|=__c==EOF;x*=__f;return!_eof;}template<class I>inline void print(I x){if(!x)pc('0');if(x<0)pc('-'),x=-x;while(x)qu[++qr]=x%10+'0',x/=10;while(qr)pc(qu[qr--]);}struct Flusher_{~Flusher_(){flush();}}io_flusher_;}using io::pc;using io::gc;using io::pstr;using io::gstr;using io::gi;using io::print;
const int mod=1;
template<typename T>inline void cmax(T&x,T y){x=max(x,y);}
template<typename T>inline void cmin(T&x,T y){x=min(x,y);}
template<typename T>inline T fplus(T x,T y){return x+y-(x+y>=mod?mod:0);}
template<typename T>inline T fminus(T x,T y){return x-y+(x-y<0?mod:0);}
template<typename T>inline void cplus(T&x,T y){x=fplus(x,y);}
template<typename T>inline void cminus(T&x,T y){x=fminus(x,y);}
template<typename T>inline T qp(T x,T y){T ans=1;while(y){if(y&1)ans=ans*x%mod;x=x*x%mod,y>>=1;}return ans;}
mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
inline int rdint(int l,int r){return uniform_int_distribution<>(l,r)(rnd);}
inline double rddbl(double l,double r){return uniform_real_distribution<>(l,r)(rnd);}
int n,a[2000005],c[2000005],ans,x,y;
vector<int>v[2000005];
void dfs(int x,int fa){
	c[x]=max(0ll,-a[x]);
	int mx=0,mx2=0;
	for(int i:v[x])if(i^fa){
		dfs(i,x);
		if(c[i]>=mx)mx2=mx,mx=c[i];
		else cmax(mx2,c[i]);
		if(c[i]+a[i]-a[x]>=mx)mx2=mx,mx=c[i]+a[i]-a[x];
		else cmax(mx2,c[i]+a[i]-a[x]);
	}
	c[x]=max({0ll,-a[x],mx2});
	for(int i:v[x])if(i^fa)ans+=max(0ll,c[i]-c[x])+max(0ll,c[i]+a[i]-a[x]-c[x]);
}
void solve(){
	cin>>n,ans=0;
	fo(i,1,n)cin>>a[i],v[i].clear();
	fo(i,2,n)cin>>x>>y,v[x].pb(y),v[y].pb(x);
	dfs(1,0),cout<<ans+c[1]+max(0ll,c[1]+a[1])<<'\n';
//	fo(i,1,n)cout<<c[i]<<" \n"[i==n];
}
signed main(){
	#ifndef QWERTIM
//	freopen(".in","r",stdin),freopen(".out","w",stdout);
	#endif
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T=1;
	cin>>T;
	while(T--)solve();
	return 0;
}