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
const int MOD=998244353,INF=1100000000000000000;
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

const int N=100005,B=350;

struct ST{
	int ad[N<<2],tr[N<<2],ss[N];
	il void pu(int id){
		tr[id]=min(tr[id<<1],tr[id<<1|1])+ad[id];
	}
	void bu(int id,int l,int r){
		ad[id]=0;
		if(l==r){
			tr[id]=ss[l];
			re;
		}
		int m=(l+r)>>1;
		bu(id<<1,l,m);
		bu(id<<1|1,m+1,r);
		pu(id);
	}
	void upd(int id,int l,int r,int ql,int qr,int t){
		if(l>=ql&&r<=qr){
			ad[id]+=t;
			tr[id]+=t;
			re;
		}
		int m=(l+r)>>1;
		if(ql<=m)upd(id<<1,l,m,ql,qr,t);
		if(qr>m)upd(id<<1|1,m+1,r,ql,qr,t);
		pu(id);
	}
	int qry(int id,int l,int r,int ql,int qr){
		if(l>=ql&&r<=qr)
			re tr[id];
		int m=(l+r)>>1,mi=INF;
		if(ql<=m)Mi(mi,qry(id<<1,l,m,ql,qr));
		if(qr>m)Mi(mi,qry(id<<1|1,m+1,r,ql,qr));
		re ad[id]+mi;
	}
}T,TT;

struct ST2{
	pii tr[N<<2],ss[N];
	il void pu(int id){
		tr[id]=min(tr[id<<1],tr[id<<1|1]);
	}
	void bu(int id,int l,int r){
		if(l==r){
			tr[id]=ss[l];
			re;
		}
		int m=(l+r)>>1;
		bu(id<<1,l,m);
		bu(id<<1|1,m+1,r);
		pu(id);
	}
	void upd(int id,int l,int r,int p,pii t){
		if(l==r){
			tr[id]=t;
			re;
		}
		int m=(l+r)>>1;
		if(p<=m)upd(id<<1,l,m,p,t);
		else upd(id<<1|1,m+1,r,p,t);
		pu(id);
	}
	pii qry(int id,int l,int r,int ql,int qr){
		if(l>=ql&&r<=qr)
			re tr[id];
		int m=(l+r)>>1;
		pii mi={INF,INF};
		if(ql<=m)Mi(mi,qry(id<<1,l,m,ql,qr));
		if(qr>m)Mi(mi,qry(id<<1|1,m+1,r,ql,qr));
		re mi;
	}
}Tu,Tv;


#define D array<int,3>
int n,q;
D p[N];
pii cp[N];

set<pii>Ru[N],Rv[N];
set<pii>et;
int od[N];


void run(){
	read(n,q);
	rep(i,n){
		INT(c,t);
		c=max(0ll,n-c);
		if(t<0)t=INF;
		cp[i]={t,c};
		p[i]={t,c,i};
	}
	rep(i,n+1)T.ss[i]=i*n,TT.ss[i]=i*(n+2);
	T.bu(1,0,n);
	TT.bu(1,0,n);
	sort(p,p+n);
	
	et.insert({0,-1});
	
	for(int i=n-1;~i;i--){
		if(T.qry(1,0,n,p[i][1],n)>0){
			T.upd(1,0,n,p[i][1],n,-n-1);
			TT.upd(1,0,n,p[i][1],n,-n-1);
			od[i]=1;
			Ru[p[i][1]].insert({p[i][0],p[i][2]});
		}
		else{
			od[i]=0;
			et.insert({p[i][0],i});
			Rv[p[i][1]].insert({-p[i][0],p[i][2]});
		}
	}
	
	rep(i,n+1){
		Ru[i].insert({INF,INF});
		Rv[i].insert({INF,INF});
	}
	rep(i,n+1){
		Tu.ss[i]=*Ru[i].begin();
		Tv.ss[i]=*Rv[i].begin();
	}
	Tu.bu(1,0,n);
	Tv.bu(1,0,n);
	
	auto W=[](int x){re (x==INF)?-1:x;};
	
	wF(W((*prev(et.end())).F));
	
	auto add_u=[&](int x){
		Ru[cp[x].S].insert({cp[x].F,x});
		Tu.upd(1,0,n,cp[x].S,*Ru[cp[x].S].begin());
		T.upd(1,0,n,cp[x].S,n,-n-1);
		TT.upd(1,0,n,cp[x].S,n,-n-1);
		od[x]=1;
	};
	auto era_u=[&](int x){
		Ru[cp[x].S].erase({cp[x].F,x});
		Tu.upd(1,0,n,cp[x].S,*Ru[cp[x].S].begin());
		T.upd(1,0,n,cp[x].S,n,n+1);
		TT.upd(1,0,n,cp[x].S,n,n+1);
		od[x]=0;
	};
	auto add_v=[&](int x){
		et.insert({cp[x].F,x});
		Rv[cp[x].S].insert({-cp[x].F,x});
		Tv.upd(1,0,n,cp[x].S,*Rv[cp[x].S].begin());
	};
	auto era_v=[&](int x){
		et.erase({cp[x].F,x});
		Rv[cp[x].S].erase({-cp[x].F,x});
		Tv.upd(1,0,n,cp[x].S,*Rv[cp[x].S].begin());
	};
	
	
	
	rep(_,q){
//		rep(i,n)wF(i,cp[i],od[i]);
		INT(x,c,t);
		x--;
		c=max(0ll,n-c);
		if(t<0)t=INF;
		if(od[x]){
			era_u(x);
			int wp=T.qry(1,0,n,0,n);
			wp=(wp<=0)?-wp+1:0;
//			wF("AA",wp);
			if(wp<=n){
				int np=Tv.qry(1,0,n,wp,n).S;
				if(np<INF){
					era_v(np);
					add_u(np);
				}
			}
		}
		else{
			era_v(x);
		}
//		wF("ERA");
		cp[x]={t,c};
		int wp=TT.qry(1,0,n,c,n);
		wp=(wp<=n)?wp:-1;
		if(c<=wp){
			int np=Tu.qry(1,0,n-1,0,wp).S;
			if(np<INF&&cp[np]<=cp[x]){
				era_u(np);
				add_v(np);
				add_u(x);
			}
			else{
				add_v(x);
			}
		}
		else{
			add_u(x);
		}
		wF(W((*prev(et.end())).F));
	}
	
	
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
