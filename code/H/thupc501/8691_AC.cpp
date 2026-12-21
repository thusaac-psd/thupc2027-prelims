// Author: Expert_Dream
// Copyright (c) 2026 Expert_Dream All rights reserved.
// #pragma GCC optimize(2,3,"Ofast","inline")
#include<bits/stdc++.h>
namespace Head{
	#define ll long long
	#define i128 __int128
	#define ull unsigned long long
	#define pii pair<int,int>
	#define pll pair<long long, long long>
	#define fs first
	#define sc second
	#define x0 _x0_
	#define y1 _y1_
	#define endl '\n'
	#define re register
	#define pb push_back
	#define vi vector<int>
	#define pq priority_queue
	#define mem(a,x) memset((a),(x),sizeof(a))
	#define debug(x) cout<<"debug:"<<x<<endl;
	#define sz(s) (int)(s.size())
	#define all(a) a.begin(),a.end()
	#define rd(l,r) (myrand()%(r-l+1)+l)
	#define print(x) {cout<<x<<endl;return;}
	#define For(x,y,z) for(int x = y;x <= z;x++)
	#define For_(x,y,z) for(int x = y;x >= z;x--)
	#define between(x, flo, top) (flo <= x && x <= top)
	#define YES (putchar('Y'),putchar('E'),putchar('S'),puts(""))
	#define Yes (putchar('Y'),putchar('e'),putchar('s'),puts(""))
	#define yes (putchar('y'),putchar('e'),putchar('s'),puts(""))
	#define NO (putchar('N'),putchar('O'),puts(""))
	#define No (putchar('N'),putchar('o'),puts(""))
	#define no (putchar('n'),putchar('o'),puts(""))
	#define el puts("")
	#define em(x) x.empty()	
    #define md(x) (((x % mod) + mod) % mod)
	#define inl __attribute__((always_inline)) inline
	using namespace std;
	template <typename Type> void gmin(Type &w1,const Type w2) { if(w2<w1) w1=w2; }
	template <typename Type> void gmax(Type &w1,const Type w2) { if(w2>w1) w1=w2; }
	template <typename Type> Type up_div(Type w1,Type w2) { return (w1/w2+(w1%w2?1:0)); }
	template <typename Type> Type gcd(Type a,Type b) {long long i=__builtin_ctz(a),j=__builtin_ctz(b),x=i>j?j:i,y;b>>=j;while(a){a>>=i;y=b-a;i=__builtin_ctz(y);b=a<b?a:b;a=y<0?-y:y;}return b<<x;}
	template <typename Type> Type lcm(Type a,Type b) {return a/gcd(a,b)*b;}
	template <typename Type> Type ksm(Type a,Type b) {int res=1;while(b){if(b&1) res=res*a;a=a*a;b>>=1;}return res;}
	template <typename Type> Type ksm(Type a,Type b,Type mod) {int res=1;while(b){if(b&1) res=(res*a)%mod;a=(a*a)%mod;b>>=1;}return res%mod;}
	inline int Sqrt(int x){int l = 1, r = sqrt((long double)x) + 10; while (l < r) {int mid = (l + r + 1 )>> 1; if (mid * mid <= x) l = mid; else r = mid - 1;}return l;}
	namespace FastIO {
		char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf;
		#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
		template <typename T> inline T read() { T s=0;int w=1;char c=gc();while(!isdigit(c)){if(c=='-')w=-1;c=gc();}while(isdigit(c))s=(s<<1)+(s<<3)+(c^48),c=gc();return s*w; }
		inline int read() { return read<int>(); }
		template <typename T> inline void read(T &s){ s=0;int w=1;char c=gc();while(!isdigit(c)){if(c=='-')w=-1;c=gc();}while(isdigit(c))s=(s<<1)+(s<<3)+(c^48),c=gc();s*=w; }
		template <typename T> inline void write(T x,char ch='\n') { if(x<0){ putchar('-'); x = -x; } static char stk[200];int top=0; do{ stk[top++]=x%10+'0'; x/=10; }while(x); while(top) putchar(stk[--top]); putchar(ch); }
		inline void write() {}
		template <typename Type> void Write(std::vector<Type> v) { for(typename std::vector<Type>::iterator it = v.begin(); it != v.end(); ++it) write(*it,' '); puts(""); }
	}using namespace FastIO;
}using namespace Head;
namespace Data{
    // #define double long double
	#define int long long
	const int mod = 998244353,inf = 0x3f3f3f3f,N = 2e6+5,M = 1e6+5,K = 3000+5;// 1000000007
	const long long linf = 0x3f3f3f3f3f3f3f3fLL;
}using namespace Data;
int n,a[N];
vi mp[N];
pii dfs(int x,int fa){
    pii ans = {-linf,-linf};
    for(auto it : mp[x]) if(it != fa) {
        pii p = dfs(it,x);
        int mx1 = 0,mx2 = 0;
        if(mx1 < p.fs) mx2 = mx1,mx1 = p.fs; else if(mx2 < p.fs) mx2 = p.fs;
        if(mx1 < p.sc) mx2 = mx1,mx1 = p.sc; else if(mx2 < p.sc) mx2 = p.sc;
        int XA = max(a[it],0ll) - max(a[x],0ll);
        int XB = max(-a[it],0ll) - max(-a[x],0ll);
        if(ans.fs < mx1 + max(XA,XB)) ans.sc = ans.fs,ans.fs = mx1 + max(XA,XB); else if(ans.sc < mx1 + max(XA,XB)) ans.sc = mx1 + max(XA,XB);
        if(ans.fs < mx2 + min(XA,XB)) ans.sc = ans.fs,ans.fs = mx2 + min(XA,XB); else if(ans.sc < mx2 + min(XA,XB)) ans.sc = mx2 + min(XA,XB);
    }return ans;
}void solve(){
    cin >> n;
    For(i,1,n) cin >> a[i];
    For(i,1,n) mp[i].clear();
    For(i,1,n - 1) {
        int u,v;cin >> u >> v;
        mp[u].pb(v),mp[v].pb(u);
    } pii ans = dfs(1,0);
    cout << abs(a[1]) + max(0ll,ans.fs) + max(0ll,ans.sc) << endl;
}signed main(){
	// freopen("std.in","r",stdin),freopen("std.out","w",stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int T=1;
	// int Case=0;
	// read(Case);
	// read(T);
	cin >> T;
	For(_,1,T) {
        // cout<<"--------test"<<_<<":\n";
        solve();
    }return 0;
}