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
void run(){
	INT(n);
	int m=(n+1)/2;
	wF(m);
	rep(i,m)wF(i+1,i+m);
	cout.flush();
	string s;
	cin>>s;
	int p=0;
	while(p<m&&s[p]==s[0])p++;
	if(s[0]=='0')wF(p+m);
	else wF(p);
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);
	int T=1;
//	cin>>T;
	while(T--)
		run();
	re 0;
}
