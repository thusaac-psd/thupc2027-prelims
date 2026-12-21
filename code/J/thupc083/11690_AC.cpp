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
ll n;
string s;
map<string,ll>mp;
void upd(string&s,ll x){
	ll sz=(ll)s.size()-1;
	forr(i,x-1,0) if(s[x]==s[i]){
		if(s[i]=='0') s[i]='1';
		else s[i]='0';
		break;
	}
	forl(i,x+1,sz) if(s[x]==s[i]){
		if(s[i]=='0') s[i]='1';
		else s[i]='0';
		break;
	}
	s[x]^=1;
}
void Dfs(string s){
	if(mp[s]>0) return ;
	mp[s]=1;
	forl(i,0,n-1){
		string t=s;
		upd(t,i);
//		if(t=="101") cerr<<"<"<<s<<' '<<i<<endl;
		Dfs(t);	
	}
}
void Dfs2(string s){
	if(s.size()==n) return mp[s]=-1,void();
	Dfs2(s+'0'),Dfs2(s+'1');
}
//st
ll chk(string s){
	forl(i,0,n-3) if(s[i]==s[i+1] && s[i]==s[i+2]) return 1;
	return (s[0]==s[1] || s[n-2]==s[n-1])?1:-1;
}
/*
1,11

111
100
->

1100000 
*/
string t;
vector<ll>v,v2,v3,ans;
ll a[1000010];
ll _;
ll pd=0;
void chk(){
	cout<<ans.size()<<endl;
	for(auto i:ans) cout<<i<<' ';
	cout<<endl;
	if(pd){
		for(auto i:ans){
			forr(j,i-1,1) if(a[j]==a[i]){
				a[j]^=1;
				break;
			}
			forl(j,i+1,n) if(a[j]==a[i]){
				a[j]^=1;
				break;
			}
			a[i]^=1;
		}
		cerr<<_<<":"<<t<<" ";
		forl(i,1,n) if(t[i]-'0'!=a[i]) cerr<<"WA!\n",exit(0);
		if(ans.size()>n) cerr<<"WA2!\n",exit(0);
		cerr<<"AC!\n";
	}
}
struct node{
	ll l,len,opt;
};
vector<node>L,R;
void solve(){
	_++;
	L.clear(),R.clear(),v3.clear();
	v.clear(),v2.clear(),ans.clear();
	cin>>n>>s;
	forl(i,1,n) a[i]=0;
	if(chk(s)==-1) return cout<<-1<<endl,void();
	s=' '+s;
	t=s;
	if(s[1]==s[2]){
		forl(i,2,n-1) if(s[i-1]=='1' && s[i]=='1' && s[i+1]=='1') s[i-1]=s[i]=s[i+1]='0',v.pb(i);
		forr(i,n,3) if(s[i]=='1'){
			if(s[i-1]=='1'){
				if(i>4) v2.pb(i-1),v2.pb(1),v2.pb(2),i--;
				else v2.pb(1),v2.pb(3),v2.pb(1),i--;
			}
			else v2.pb(i-1),v2.pb(i-2);
		}
		for(auto i:v2) ans.pb(i);
		for(auto i:v) ans.pb(i);
		if(s[1]=='1') ans.pb(1);
		chk();
	}
	else if(s[n]==s[n-1]){
		reverse(s.begin()+1,s.end());
		forl(i,2,n-1) if(s[i-1]=='1' && s[i]=='1' && s[i+1]=='1') s[i-1]=s[i]=s[i+1]='0',v.pb(i);
		forr(i,n,3) if(s[i]=='1'){
			if(s[i-1]=='1'){
				if(i>4) v2.pb(i-1),v2.pb(1),v2.pb(2),i--;
				else v2.pb(1),v2.pb(3),v2.pb(1),i--;
			}
			else v2.pb(i-1),v2.pb(i-2);
		}
		for(auto i:v2) ans.pb(i);
		for(auto i:v) ans.pb(i);
		if(s[1]=='1') ans.pb(1);
		for(auto&i:ans) i=n-i+1;
		chk();
	}
	else{
		forl(i,2,n) if(s[i-1]=='1' && s[i]=='1' && s[i+1]=='1') s[i-1]=s[i]=s[i+1]='0',v.pb(i);
		ll rt=-1;
		forl(i,2,n-1) if(s[i-1]=='0' && s[i]=='0' && s[i+1]=='0') rt=i;
		if(rt==-1) cerr<<"?",exit(0);
		forl(i,1,rt-2) if(s[i]=='1'){
			if(s[i+1]=='1') L.pb({i,2,0}),i++;
			else L.pb({i,1,0});
		}
		forr(i,n,rt+2) if(s[i]=='1'){
			if(s[i-1]=='1') R.pb({i-1,2,1}),i--;
			else R.pb({i,1,1});
		}
		while(L.size() && R.size()){
			if(L.size()<R.size()) swap(L,R);
			v2.clear();
			node p=L.back(),q=R.back();
			L.pop_back(),R.pop_back();
			if(p.len>q.len) swap(p,q);
			ll l=p.l,r=q.l;
			if(p.opt) l+=p.len-1;
			if(q.opt) r+=q.len-1;
			if(p.len!=q.len){ //100011
				if(p.opt==0) v2.pb(l+1),v2.pb(r-1),v2.pb(l+2);
				else v2.pb(l-1),v2.pb(r+1),v2.pb(l-2);
			}
			else{
				if(!L.size()){
					if(l>r) swap(l,r);
					if(p.len==2){//1100011
						v2.pb(l+4),v2.pb(l+5),v2.pb(l+1),v2.pb(r-1),v2.pb(l+3);
					}
					else if(l==1) v2.pb(1),v2.pb(r-1),v2.pb(r-2);
					else if(r==n) v2.pb(n),v2.pb(l+1),v2.pb(l+2);
					else{
						v2.pb(l+1),v2.pb(l+2),v2.pb(l+2),v2.pb(l+3),v2.pb(r-1),v2.pb(r-2);
					}
				}
				else{
					node w=L.back(); L.pop_back();
					ll z=w.l;
					if(w.opt) z+=w.len-1;
					if(p.len!=w.len){
						R.pb(q);
						if(p.opt==0){//1011000
							if(p.len==1){
								v2.pb(l+2),v2.pb(z+1),v2.pb(l+1),v2.pb(l+1),v2.pb(l+2);
							}
							else{
								v2.pb(l+3),v2.pb(z+1),v2.pb(z+2),v2.pb(l+1),v2.pb(l+3);
							}
						}
						else{
							if(p.len==1){
								v2.pb(l-2),v2.pb(z-1),v2.pb(l-1),v2.pb(l-1),v2.pb(l-2);
							}
							else{
								v2.pb(l-3),v2.pb(z-1),v2.pb(z-2),v2.pb(l-1),v2.pb(l-3);
							}
						}
					}
					else if(p.len==1){//10100001
						if(p.opt==0){
							v2.pb(r-1),v2.pb(z+1),v2.pb(z+2),v2.pb(l+1),v2.pb(l+2);
						}
						else{
							v2.pb(r+1),v2.pb(z-1),v2.pb(z-2),v2.pb(l-1),v2.pb(l-2);
						}
					}
					else{//p.len==2 11011000011
						if(p.opt==0){
							v2.pb(l+2),v2.pb(z+1),v2.pb(l+1),v2.pb(r-1),v2.pb(l+1),v2.pb(l+3);
						}
						else{
							v2.pb(l-2),v2.pb(z-1),v2.pb(l-1),v2.pb(r+1),v2.pb(l-1),v2.pb(l-3);
						}
					}
				}
			}
			reverse(v2.begin(),v2.end());
			for(auto j:v2) v3.pb(j);
		}
		if(L.size()<R.size()) swap(L,R);
		for(auto i:L){
			ll x=i.l;
			if(i.opt) x+=i.len-1;
			if(i.opt==0){
				if(i.len==1) ans.pb(x+1),ans.pb(x+2);
				else if(x<n-3) ans.pb(x+1),ans.pb(n),ans.pb(n-1);
				else ans.pb(n),ans.pb(n-2),ans.pb(n);
			}
			else{
				if(i.len==1) ans.pb(x-1),ans.pb(x-2);
				else if(x>4) ans.pb(x-1),ans.pb(1),ans.pb(2);
				else ans.pb(1),ans.pb(3),ans.pb(1);
			}
		}
		reverse(v3.begin(),v3.end());
		for(auto i:v3) ans.pb(i);
		for(auto i:v) ans.pb(i);
		chk();
	}
//	Dfs2("");
//	Dfs(s);
//	for(auto i:mp){
//		if(i.y==-1){
//			cout<<chk(i.x)<<' '<<i.x<<endl;
//		}
//		else if(chk(i.x)==-1) cout<<"<<"<<i.x<<endl;
//	}
//	mp.clear();
}
int main()
{
    Init();
//   freopen("J.in","r",stdin);
//   freopen(".out","w",stdout);
    IOS;
    _t_=1;
   cin>>_t_;
    while(_t_--)
        solve();
    QwQ;
}
