#include<bits/stdc++.h>
#include<cassert>
#define maxn 550100
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define int long long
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

template<typename T=int>struct Vec{
	T x,y;
	Vec():x(0),y(0){}
	Vec(T _x,T _y):x(_x),y(_y){}
	Vec operator +(Vec B){return Vec(x+B.x,y+B.y);}
	Vec operator -(){return Vec(-x,-y);}
	Vec operator -(Vec B){return Vec(x-B.x,y-B.y);}
	Vec operator *(T k){return Vec(x*k,y*k);}
	Vec operator /(T k){return Vec(x/k,y/k);}
	T operator *(Vec B){return x*B.x+y*B.y;}
	T operator ^(Vec B){return x*B.y-y*B.x;}
	long double norm(){return sqrtl((ld)x*x+y*y);}
	T norm2(){return x*x+y*y;}
	bool operator ==(Vec B){return x==B.x&&y==B.y;}
	bool operator !=(Vec B){return x!=B.x||y!=B.y;}
	bool operator <(Vec B){return x==B.x?y<B.y:x<B.x;}
	bool operator <<(Vec B){return (y<0)^(B.y<0)?(B.y<0):((*this)^B)>0||((*this)^B)==0&&x>0&&B.x<0;}
	Vec trans(double a11,double a12,double a21,double a22){return Vec(x*a11+y*a12,x*a21+y*a22);}
	Vec spin(double the){return (*this).trans(cos(the),-sin(the),sin(the),cos(the));}
	friend istream& operator >>(istream& in,Vec& v){in>>v.x>>v.y;return in;}
	friend ostream& operator <<(ostream& out,Vec v){out<<'('<<v.x<<','<<v.y<<')';return out;}
};
using vec=Vec<>;
vec a[3],b[3];
int id[3];
inline void solve(int){
	cin>>a[0]>>a[1]>>a[2]>>b[0]>>b[1]>>b[2];
	if((b[0]-a[0]^a[1]-a[0])%(a[2]-a[0]^a[1]-a[0])!=0) return cout<<"No\n",void();
	if((b[0]-a[0]^a[2]-a[0])%(a[1]-a[0]^a[2]-a[0])!=0) return cout<<"No\n",void();
	if(((b[0]-a[0]^a[1]-a[0])/(a[2]-a[0]^a[1]-a[0])-(b[0]-a[0]^a[2]-a[0])/(a[1]-a[0]^a[2]-a[0]))%3) return cout<<"No\n",void();
	vector<vec>tmp[2];
	tmp[0].emplace_back(a[1]-a[0]),tmp[0].emplace_back(a[2]-a[1]),tmp[0].emplace_back(a[0]-a[2]);
	tmp[1].emplace_back(b[1]-b[0]),tmp[1].emplace_back(b[2]-b[1]),tmp[1].emplace_back(b[0]-b[2]);
	iota(id,id+3,0);
	do{
		int fl=1;
		for(int i=0;i<3;i++) fl&=tmp[0][i]==tmp[1][id[i]];
		if(fl) return cout<<"Yes\n",void();
	}while(next_permutation(id,id+3));
	cout<<"No\n";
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