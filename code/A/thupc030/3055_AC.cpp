#include<bits/stdc++.h>
#include <cassert>
// #define int long long
#define ld long double
#define ULL unsigned long long
#define rep(i,n) for(int i=1;i<=(n);++i)
#define re0d(i,n,d) for(int i=0;i<=(n);i+=d)
#define reb(i,n) for(int i=0;i<(n);++i)
#define re0(i,n) for(int i=0;i<=(n);++i)
#define re2(i,n) for(int i=2;i<=(n);++i)
#define lop(i,n) for(int i=(n);i;--i)
#define lob(i,n) for(int i=(n);~i;--i)
#define hh(i,a,b) for(int i=(a);i<=(b);++i)
#define hp(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define eb emplace_back
#define mem(a,b) memset(a,b,sizeof a)
#define cpy(a,b) memcpy(a,b,sizeof a)
#define ppct __builtin_popcount
#define pii pair<int,int>
#define X first
#define Y second
#define FILEIN(s) freopen(s".in","r",stdin)
#define FILEOUT(s) freopen(s".out","w",stdout)
#define FILE(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
#define ls rt<<1
#define rs rt<<1|1
#define lson l,m,ls
#define rson m+1,r,rs
#define prq priority_queue
#define mkp make_pair
#define pair32 pair<int32_t,int32_t>
#define lb lower_bound
#define ALL_(vc) vc.begin(),vc.end()
#define cmin(a, b) ((a) > (b) ? (a) = (b) : 0)
#define cmax(a, b) ((a) < (b) ? (a) = (b) : 0)
#define Add(x,y) (((x)+=(y))>=mod&&((x)-=mod))
#define Del(x,y) (((x)-=(y))<0&&((x)+=mod))
using namespace std;
int INDEX__;
const int mod=998244353;
#ifndef int
using LL = long long;
const LL INF_LL=1e18;
const int INF=1e9;
#else
const int INF_LL=1e18;
const int INF=1e9;
#endif
double Time(){return 1.*clock()/CLOCKS_PER_SEC;}
int p2w(int a){return a*a;}
int qp(ULL a,int b=mod-2){ULL s=1;a%=mod;for(;b;b>>=1,(a*=a)%=mod)if(b&1)(s*=a)%=mod;return s;}
const int N=3e6+7;
int cnt[26];
int solve(){
	reb(i,26)cnt[i]=0;
	string s,t;
	cin>>s>>t;
	for(char c:s)
	cnt[c-'a']^=1;
	for(char c:t)
	cnt[c-'a']^=1;
	reb(i,26)if(cnt[i])return cout<<"0",0;
	cout<<1;
	return 0;
}
main(){
	// FILE("txt");
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int T = 1;
	cin >> T;
	while(T--)++INDEX__,solve();
	// cerr << Time() << '\n';
	return 0;
}
/*
Things to check
Have you #define int long long
Is your MB enough
Is it multiple/single testcase?
Think Twice,Code Once
int64_t!=long long
*/