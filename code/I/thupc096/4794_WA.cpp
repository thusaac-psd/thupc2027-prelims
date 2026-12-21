#include <bits/stdc++.h>
#define pb push_back
#define sz(a) ((int)a.size())
#define re return
#define all(a) a.begin(),a.end()
#define rept(i,a,b) for(int i=(a);i<(b);i++)
#define rep(i,a) rept(i,0,a)
#define vi vector<int>
#define pii pair<int,int>
#define F first
#define S second
#define de(x) cout<<#x<<"="<<x<<"\n"
#define int long long
#define il inline
#define db double
#define ld long db
using namespace std;
const int MOD=998244353,INF=1000000000000000000;
template<typename T>inline bool Mx(T &a,T b){re b>a?a=b,1:0;}
template<typename T>inline bool Mi(T &a,T b){re b<a?a=b,1:0;}
void FIO(string s){
	freopen((s+".in").c_str(),"r",stdin);
	freopen((s+".out").c_str(),"w",stdout);
}
namespace IO{
	#define SP " "
	#define EL "\n"
	void _Writeint(ostream &o,__int128 x){if(x<0)o<<'-',x=-x;if(x>9)_Writeint(o,x/10);o<<(signed)(x%10);}
	ostream &operator<<(ostream &o,__int128 x){_Writeint(o,x);re o;}
	istream &operator>>(istream &o,__int128 &x){bool fl=0;char c;x=0;while(o>>c&&!isdigit(c))fl=(c==45);if(isdigit(c)){do x=x*10+c-48;while(o.get(c)&&isdigit(c));if(o)o.unget();}if(fl)x=-x;re o;}
	template<typename T>istream &operator>>(istream &o,vector<T>&v){for(T&x:v)o>>x;re o;}
	template<typename T>ostream &operator<<(ostream &o,const vector<T>&v){rep(i,sz(v))o<<v[i]<<(i==sz(v)-1?"":SP);re o;}
	template<typename T,typename U>istream &operator>>(istream &o,pair<T,U>&p){re o>>p.F>>p.S;}
	template<typename T,typename U>ostream &operator<<(ostream &o,const pair<T,U>&p){re o<<p.F<<SP<<p.S;}
	template<typename...Args>il void read(Args&...args){(cin>>...>>args);}
	template<typename...Args>il void write(const Args&...args){(cout<<...<<args);}
	template<typename...Args>il void wF(const Args&...args){int n=0;((cout<<args<<(++n==sizeof...(args)?EL:SP)),...);}
}using namespace IO;
#define INT(...) int __VA_ARGS__;read(__VA_ARGS__)
#define VI(v,a) vi v(a);read(v);
pii p[3],q[3];
void run(){
	rep(i,3)read(p[i]);
	rep(i,3)read(q[i]);
	int ux=p[1].F-p[0].F,uy=p[1].S-p[0].S;
	int vx=p[2].F-p[0].F,vy=p[2].S-p[0].S;
	rep(i,3){
		int x=q[i].F-p[0].F,y=q[i].S-p[0].S;
		// ux*a+vx*b=x
		// uy*a+vy*b=y
		assert(uy*vx!=ux*vy);
		int a=(y*vx-x*vy)/(uy*vx-ux*vy);
		int b=(y*ux-x*uy)/(vy*ux-vx*uy);
		if(ux*a+vx*b!=x||uy*a+vy*b!=y||(a+b*2)%3!=i)
			re wF("No");
		q[i]={a,b};
	}
	vector<pii>vp{{0,1},{0,-1},{-1,0},{1,0},{-1,1},{1,-1}};
	rep(i,3)rept(j,i+1,3){
		bool fl=0;
		for(pii pp:vp){
			pii np={q[i].F-q[j].F,q[i].S-q[j].S};
			if(pp==np)fl=1;
		}
		if(!fl)re wF("No");
	}
	wF("Yes");
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);
	int T=1;
	cin>>T;
	while(T--)
		run();
	re 0;
}
