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
const int N=300005;
int n,m,s,l;
int a[N],b[N],w[N];
vector<pii>in[N],ot[N];
bool qt[N];

int ffa[N];
int fi(int x){re (x==ffa[x])?x:(ffa[x]=fi(ffa[x]));}

int id[N],od[N],ea[N],vis[N];

void dfs(int u){
	if(vis[u])re;vis[u]=1;
	for(auto [i,w]:ot[u])if(!ea[w])dfs(i);
}
void dfs2(int u){
	if(vis[u]&2)re;vis[u]|=2;
	for(auto [i,w]:in[u])if(!ea[w])dfs2(i);
}


void run(){
	read(n,m);
	rep(i,m){
		INT(x,y,z);
		a[i]=--x;
		b[i]=--y;
		w[i]=z;
		ot[x].pb({y,i});
		in[y].pb({x,i});
	}
	read(s,l);
	s--;
	rep(_,l){
		INT(x);
		qt[--x]=1;
	}
	rep(i,n)id[i]=sz(in[i])+INF*(i==s);
	rep(i,n)od[i]=sz(ot[i])+INF*qt[i];
	queue<int>qq;
	rep(i,n)if(!id[i]||!od[i])qq.push(i);
	while(sz(qq)){
		int x=qq.front();qq.pop();
		for(auto [y,i]:in[x])if(!ea[i]){
			ea[i]=1;
			if(!--od[y])qq.push(y);
		}
		for(auto [y,i]:ot[x])if(!ea[i]){
			ea[i]=1;
			if(!--id[y])qq.push(y);
		}
	}
	dfs(s);
	rep(i,n)if(qt[i])dfs2(i);
	rep(i,m)if(vis[a[i]]<3)ea[i]=1;
	vector<pii>vp;
	rep(i,m)if(!ea[i])vp.pb({w[i],i});
	sort(all(vp));
	reverse(all(vp));
	rep(i,n+1)ffa[i]=(qt[i]?n:i);
	for(auto [w,i]:vp){
		int x=a[i],y=b[i];
		x=fi(x);y=fi(y);
		if(x!=y)ffa[x]=y,ea[i]=1;
	}
	int ans=0;
	rep(i,m)if(!ea[i])ans+=w[i];
	wF(ans);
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
