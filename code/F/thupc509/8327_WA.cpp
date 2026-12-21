bool M1;
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#define uint unsigned int
#define ll long long
#define ull unsigned long long
#define LL __int128
#define db double
#define LD long double
#define Pii pair<int,int>
#define Pll pair<ll,ll>
#define Pull pair<ull,ull>
#define Pdb pair<db,db>
#define fir first
#define sec second
#define vec vector<int>
#define pb push_back
#define qlr cerr<<"qlr\n"
#define dyh cerr<<"dyh\n"
#define pc(x) __builtin_popcount(x)
#define uni(x,y) uniform_int_distribution<int>(x,y)(rng)
#define unl(x,y) uniform_int_distribution<ll>(x,y)(rng)
#define unr(x,y) uniform_real_distribution<LD>(x,y)(rng)
#define F(i,a,b) for(int i=a,i##end=b;i<=i##end;i++)
#define UF(i,a,b) for(int i=a,i##end=b;i>=i##end;i--)
#define look_memory cerr<<'\n'<<abs(&M1-&M2)/1024.0/1024<<'\n'
#define look_time cerr<<'\n'<<clock()*1.0/CLOCKS_PER_SEC<<'\n'
mt19937 rng(time(0)^(*new int));
const int INF=0x3f3f3f3f;
const int Mod=998244353;
template<typename T>
inline void inc(T &a,T b){
	if(b<0) b+=Mod;
	a+=b;
	if(a>=Mod) a-=Mod;
}
template<typename T>
inline void dec(T &a,T b){
	if(b<0) b+=Mod;
	a-=b;
	if(a<0) a+=Mod;
}
template<typename T>
inline void muc(T &a,T b){
	a=a*b%Mod;
}
template<typename T>
inline bool chkmin(T &a,T b){
	if(a<=b) return false;
	a=b;
	return true;
}
template<typename T>
inline bool chkmax(T &a,T b){
	if(a>=b) return false;
	a=b;
	return true;
}
int _T;
int n,tot;
ll sum;
ll a[200010];
vec ans[1000010];
map<ll,vec> mp;
void add1(int x,int y){
	tot++;
	ans[tot].pb(x);
	ans[tot].pb(y);
}
void add2(int x,int y,int z){
	tot++;
	ans[tot].pb(x);
	ans[tot].pb(y);
	ans[tot].pb(z);
}
void solve(){
	F(i,1,tot) ans[i].clear();
	tot=0;
	cin>>n;
	F(i,1,n) cin>>a[i];
	sum=0;
	F(i,1,n) sum+=a[i];
	mp.clear();
	F(i,1,n) mp[a[i]].pb(i);
	while(!mp.empty()){
		ll x=mp.begin()->fir;
		vec V=mp.begin()->sec;
		sort(V.begin(),V.end());
		// cerr<<x<<' '<<mp.size()<<' '<<V.size()<<'\n';
		// if(x>100) break;
		mp.erase(mp.begin());
		if(mp.empty()&&(int)V.size()==1) break;
		if((int)V.size()==1){
			cout<<"No\n";
			return;
		}
		if(sum/x%2!=0&&sum/x%3!=0){
			cout<<"No\n";
			return;
		}
		else if(sum/x%2==0&&sum/x%3!=0){
			if(V.size()%2==1){
				cout<<"No\n";
				return;
			}
			for(int i=0;i<(int)V.size();i+=2){
				add1(V[i],V[i+1]);
				mp[x*2].pb(V[i]);
			}
		}
		else if(sum/x%2!=0&&sum/x%3==0){
			if(V.size()%3==1){
				cout<<"No\n";
				return;
			}
			for(int i=0;i<(int)V.size();i+=3){
				add2(V[i],V[i+1],V[i+2]);
				mp[x*3].pb(V[i]);
			}
		}
		else{
			if(V.size()%2==1){
				add2(*(V.end()-3),*(V.end()-2),*(V.end()-1));
				mp[x*3].pb(*(V.end()-3));
				F(i,1,3) V.pop_back();
			}
			for(int i=0;i<(int)V.size();i+=2){
				add1(V[i],V[i+1]);
				mp[x*2].pb(V[i]);
			}
		}
	}
	cout<<"Yes\n";
	cout<<tot<<'\n';
	F(i,1,tot){
		cout<<ans[i].size()<<' ';
		for(auto j:ans[i]) cout<<j<<' ';
		cout<<'\n';
	}
}
bool M2;
int main(){
	srand(time(0)^(*new int));
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>_T;
	while(_T--) solve();
	look_memory;
	look_time;
	return 0;
}
/*
4
1
2
3
4
*/