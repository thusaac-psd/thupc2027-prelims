/*
author: Yuneko
*/
//#pragma GCC optimize("Ofast")
//#pragma GCC optimize("unroll-loops")
//#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,tune=native")
#include<bits/stdc++.h>
using namespace std;
//#define map unordered_map
#define re register
#define ll long long
#define cll const ll
#define forl(i,a,b) for(re ll (i)=(a);i<=(b);(i)++)
#define forr(i,a,b) for(re ll (i)=(a);i>=(b);(i)--)
#define forll(i,a,b,c) for(re ll (i)=(a);i<=(b);(i)+=(c))
#define forrr(i,a,b,c) for(re ll (i)=(a);i>=(b);(i)-=(c))
#define pii pair<ll,ll>
#define mid ((l+r)>>1)
#define lowbit(x) ((x)&-(x))
#define pb push_back
#define IOS ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
#define endl '\n'
#define QwQ return 0;
#define db long double
#define ull unsigned long long
#define lcm(x,y) (1ll*(x)/__gcd(x,y)*(y))
#define Sum(x,y) (1ll*((x)+(y))*((y)-(x)+1)/2)
#define x first
#define y second
#define aty cout<<"Yes\n";
#define atn cout<<"No\n";
#define cfy cout<<"YES\n";
#define cfn cout<<"NO\n";
#define xxy cout<<"yes\n";
#define xxn cout<<"no\n";
#define printcf(x) x?cout<<"YES\n":cout<<"NO\n";
#define printat(x) x?cout<<"Yes\n":cout<<"No\n";
#define printxx(x) x?cout<<"yes\n":cout<<"no\n";
#define maxqueue priority_queue<ll>
#define minqueue priority_queue<ll,vector<ll>,greater<ll>>
#define IM (ll)1e9
#define LM (ll)1e18
#define MIM (ll)-1e9
#define MLM (ll)-1e18
#define sort stable_sort
ll rd(ll&x){cin>>x;return x;}ll rd(){ll x;cin>>x;return x;}
ll pw(ll x,ll y,ll mod){if(mod==1)return 0;if(y==0)return 1;if(x==0)return 0;ll an=1,tmp=x;while(y){if(y&1)an=(an*tmp)%mod;tmp=(tmp*tmp)%mod;y>>=1;}return an;}
ll pw(ll x){return 1ll<<x;}
template<typename T1,typename T2>bool Max(T1&x,T2 y){if(y>x)return x=y,1;return 0;}template<typename T1,typename T2>bool Min(T1&x,T2 y){if(y<x)return x=y,1;return 0;}ll Ss=chrono::steady_clock::now().time_since_epoch().count();mt19937_64 Apple(Ss);ll rand_lr(ll l,ll r){return Apple()%(r-l+1)+l;}
cll mod=998244353,N=3e5+10;ll fac[N],inv[N];void init(){fac[0]=1;forl(i,1,N-5)fac[i]=i*fac[i-1],fac[i]%=mod;inv[N-5]=pw(fac[N-5],mod-2,mod);forr(i,N-5,1)inv[i-1]=inv[i]*i%mod;}ll C(ll n,ll m){if(n<m || m<0)return 0;return (fac[n]%mod)*(inv[n-m]*inv[m]%mod)%mod;}
void add(ll&x,ll y){x=((x+y)%mod+mod)%mod;}
ll _t_,lg[1000010];
struct BIT{
    ll maxn;
    ll tree[1000010];
    void clear(ll l){forl(i,0,l) tree[i]=0;}
    void add(ll x,ll y){for(;x<=maxn;x+=lowbit(x)) tree[x]+=y;}
    ll query(ll x){ll S=0;for(;x;x-=lowbit(x)) S+=tree[x];return S;}
    ll query(ll l,ll r){return query(r)-query(l-1);}
};
void Init(){forl(i,2,1e6+5) lg[i]=lg[i>>1]+1;}
//xw
ll A,B,S;
ll n,all,pd;
ll a[200010];
vector<ll>G[65][40];
ll c[40];
struct node{
	ll x,y,z;
};
vector<node>ans;
void upd(ll x,ll y){
	ll s2=0,s3=0;
	while(x%2==0) x/=2,s2++;
	while(x%3==0) x/=3,s3++;
	G[s2][s3].pb(y);
	if(all==-1) all=x;
	else if(all!=x) pd=0;
}
//st
/*
0000
3200
0000

8110
2010
0000

1
10
1 1 1 1 1 1 1 1 3 9
*/
void solve(){
	S=A=B=0;
	ans.clear();
	pd=1;
	forl(i,0,61) forl(j,0,39) G[i][j].clear();
	cin>>n;
	all=-1;
	forl(i,1,n) cin>>a[i],upd(a[i],i),S+=a[i];
	if(!pd) return cout<<"No\n",void();
	ll nw=S;
	while(nw%2==0) A++,nw/=2;
	while(nw%3==0) B++,nw/=3;
	if(nw!=all) return cout<<"No\n",void();
	forl(i,0,A-1){
		forl(j,0,B) c[j]=0;
		forr(j,B,1){
			if(((ll)G[i][j].size()-c[j]*3)<0) c[j-1]+=(c[j]*3-(ll)G[i][j].size());
			else if(((ll)G[i][j].size()-c[j]*3)&1) c[j-1]++;
		}
		forl(j,0,B) if(c[j]>n) return cout<<"No\n",void();
		forl(j,0,0){
			if(((ll)G[i][j].size()-c[j]*3)<0) return cout<<"No\n",void();
			else if(((ll)G[i][j].size()-c[j]*3)&1) return cout<<"No\n",void();
		}
//		forl(j,0,5) cerr<<c[j]<<" \n"[j==5];
		forl(j,0,B) if(c[j]){
			if(c[j]*3>G[i][j].size()) return cout<<"No\n",void();
			forl(k,1,c[j]){
				ll x=G[i][j].back(); G[i][j].pop_back();
				ll y=G[i][j].back(); G[i][j].pop_back();
				ll z=G[i][j].back(); G[i][j].pop_back();
				ll u=min({x,y,z}),w=max({x,y,z}),v=x^y^z^u^w;
				ans.pb({u,v,w}),G[i][j+1].pb(u); 
			}
		}
		forl(j,0,B) if(G[i][j].size()){
			if(G[i][j].size()&1) return cout<<"No\n",void();
			while(G[i][j].size()){
				ll x=G[i][j].back(); G[i][j].pop_back();
				ll y=G[i][j].back(); G[i][j].pop_back();
				if(x>y) swap(x,y);
				ans.pb({x,y,0}),G[i+1][j].pb(x);
			}
		}
	}
	forl(i,A,A) forl(j,0,B-1) while(G[i][j].size()){
		if(G[i][j].size()%3) return cout<<"No\n",void();
		while(G[i][j].size()){
			ll x=G[i][j].back(); G[i][j].pop_back();
			ll y=G[i][j].back(); G[i][j].pop_back();
			ll z=G[i][j].back(); G[i][j].pop_back();
			ll u=min({x,y,z}),w=max({x,y,z}),v=x^y^z^u^w;
			ans.pb({u,v,w}),G[i][j+1].pb(u); 
		}
	}
	cout<<"Yes\n"<<ans.size()<<endl;
	for(auto i:ans){
		if(i.z) cout<<3<<' '<<i.x<<' '<<i.y<<' '<<i.z<<endl;
		else cout<<2<<' '<<i.x<<' '<<i.y<<endl;
	}
}
int main()
{
    Init();
//   freopen(".in","r",stdin);
//   freopen(".out","w",stdout);
    IOS;
    _t_=1;
   cin>>_t_;
    while(_t_--)
        solve();
    QwQ;
}
