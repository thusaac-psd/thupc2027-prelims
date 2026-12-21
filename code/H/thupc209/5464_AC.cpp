#include<bits/stdc++.h>
using namespace std;
namespace my_std{
	#define ll long long
	#define bl bool
	ll my_pow(ll a,ll b,ll mod){
		ll res=1;
		if(!b) return 1;
		while(b){
			if(b&1) res=(res*a)%mod;
			a=(a*a)%mod;
			b>>=1;
		}
		return res;
	}
	ll qpow(ll a,ll b){
		ll res=1;
		if(!b) return 1;
		while(b){
			if(b&1) res*=a;
			a*=a;
			b>>=1;
		}
		return res;
	}
	#define db double
	#define pf printf
	#define pc putchar
	#define fr(i,x,y) for(register ll i=(x);i<=(y);i++)
	#define pfr(i,x,y) for(register ll i=(x);i>=(y);i--)
	#define go(u) for(ll i=head[u];i;i=e[i].nxt)
	#define enter pc('\n')
	#define space pc(' ')
	#define fir first
	#define sec second
	#define MP make_pair
	#define il inline
	#define inf 8e18
	#define random(x) rand()*rand()%(x)
	#define inv(a,mod) my_pow((a),(mod-2),(mod))
	il ll read(){
		ll sum=0,f=1;
		char ch=0;
		while(!isdigit(ch)){
			if(ch=='-') f=-1;
			ch=getchar();
		}
		while(isdigit(ch)){
			sum=sum*10+(ch^48);
			ch=getchar();
		}
		return sum*f;
	}
	il void write(ll x){
		if(x<0){
			x=-x;
			pc('-');
		}
		if(x>9) write(x/10);
		pc(x%10+'0');
	}
	il void writeln(ll x){
		write(x);
		enter;
	}
	il void writesp(ll x){
		write(x);
		space;
	}
}
using namespace my_std;
ll t,n,a[2000020],head[2000020],cnt=0;
ll f[2000020],g[2000020],ans=0;
struct node{
	ll nxt,to;
}e[4000040];
il void add(ll u,ll v){
	e[++cnt].nxt=head[u];
	e[cnt].to=v;
	head[u]=cnt;
}
il void clr(){
	fr(i,1,n) head[i]=0;
	cnt=ans=0;
}
void dfs(ll fa,ll u){
	ll pref=max(0ll,-a[u]),preg=max(0ll,a[u]); 
	go(u){
		ll v=e[i].to;
		if(v==fa) continue;
		dfs(u,v);
		ans=max(ans,pref+max(0ll,a[u]-a[v])+g[v]);
		ans=max(ans,preg+max(0ll,a[v]-a[u])+f[v]);
		pref=max(pref,f[v]+max(0ll,a[v]-a[u]));
		preg=max(preg,g[v]+max(0ll,a[u]-a[v]));
	}
	ans=max(ans,pref);
	ans=max(ans,preg);
	f[u]=pref;
	g[u]=preg;
}
int main(){
	t=read();
	while(t--){
		n=read();
		fr(i,1,n) a[i]=read();
		fr(i,2,n){
			ll u=read(),v=read();
			add(u,v);
			add(v,u);
		}
		dfs(0,1);
		writeln(ans);
		clr();
	}
}