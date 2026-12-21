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
	VI(v,n);
	int s=0;
	for(int i:v)s+=i;
	int x=0,y=0;
	while(s%2==0)x++,s/=2;
	while(s%3==0)y++,s/=3;
	vector<vi>tv(x+1,vi(y+1,s));
	rep(i,x)rep(j,y+1){
		tv[i+1][j]=tv[i][j]*2;
	}
	rep(i,x+1)rep(j,y){
		tv[i][j+1]=tv[i][j]*3;
	}
	x++;y++;
	vector<vector<vi>>nv(x,vector<vi>(y,vi(0)));
	s=0;
	rep(i,x)rep(j,y){
		rep(k,n)if(v[k]==tv[i][j])
			nv[i][j].pb(k+1);
		s+=sz(nv[i][j]);
	}
	if(s<n)re wF("No");
	vector<array<int,3>>ans;
	auto POP=[&](int a,int b,int d){
		int l=sz(nv[a][b]);
		if(d==2){
			int x=nv[a][b][l-1],y=nv[a][b][l-2];
			if(x>y)swap(x,y);
			nv[a+1][b].pb(x);
			ans.pb({x,y,-1});
			nv[a][b].erase(nv[a][b].end()-1);
			nv[a][b].erase(nv[a][b].end()-1);
		}
		else{
			int x=nv[a][b][l-1],y=nv[a][b][l-2],z=nv[a][b][l-3];
			if(x>y)swap(x,y);
			if(y>z)swap(y,z);
			if(x>y)swap(x,y);
			nv[a][b+1].pb(x);
			ans.pb({x,y,z});
			nv[a][b].erase(nv[a][b].end()-1);
			nv[a][b].erase(nv[a][b].end()-1);
			nv[a][b].erase(nv[a][b].end()-1);
		}
	};
	rep(i,y){
		rep(j,x){
			if(i==y-1&&j==x-1)break;
			while(1){
				if((sz(nv[j][i])%3==0&&i<y-1)||sz(nv[j][i])==0)break;
				if(sz(nv[j][i])==1){
					int nj=j-1;
					while(nj>=0&&sz(nv[nj][i])<6)nj--;
					if(nj<0)re wF("No");
					POP(nj,i,2);
					POP(nj,i,2);
					POP(nj,i,2);
					continue;
				}
				POP(j,i,2);
			}
		}
		if(i==y-1)break;
		rep(j,x){
			while(sz(nv[j][i]))
				POP(j,i,3);
		}
	}
	wF("Yes");
	wF(sz(ans));
	for(auto [a,b,c]:ans){
		if(c<0)wF(2,a,b);
		else wF(3,a,b,c);
	}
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
