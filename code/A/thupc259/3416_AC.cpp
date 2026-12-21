#include<bits/stdc++.h>
#include<cassert>
#define maxn 550100
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
// #define int long long
inline ll sqr(ll x){return x*x;}
inline ll min(ll x,ll y){return x+=(y<x)*(y-x);}
inline ll max(ll x,ll y){return x+=(x<y)*(y-x);}
inline ll min(ll x,ll y,ll z){return min(min(x,y),z);}
inline ll max(ll x,ll y,ll z){return max(max(x,y),z);}
using namespace std;
mt19937_64 yrand((std::chrono::high_resolution_clock::now()).time_since_epoch().count());
const int Mod=998244353,N=2e5,inf=(int)1e18+7,Inv=(Mod+1)/2,Blen=1000,V=1e9;
inline int reduce(int x){return x-(x>=Mod)*Mod;}
inline int reduce(int x,int Mod){return x-(x>=Mod)*Mod;}

string str1,str2;
inline void solve(int){
	cin>>str1>>str2;
	int ans=0;
	for(auto ch:str1) ans^=1<<ch-'a';
	for(auto ch:str2) ans^=1<<ch-'a';
	cout<<(ans==0);
}
signed main(){
	// #define FILE "test"
	#ifdef LOCAL
	assert(freopen("test.in","r",stdin));
	assert(freopen("test.out","w",stdout));
	#elif !defined(ONLINE_JUDGE)&&defined(FILE)
	assert(freopen(FILE".in","r",stdin));
	assert(freopen(FILE".out","w",stdout));
	#endif
	ios::sync_with_stdio(0),cin.tie(0);
	// init();
	signed T=1;
	cin>>T;
	for(int Tid=0;Tid<T;Tid++) solve(Tid);
	cerr<<"Time: "<<clock()*1000/CLOCKS_PER_SEC<<" ms\n";
	return 0;
}