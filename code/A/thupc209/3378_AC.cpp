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
ll t,n,m,cnt[33],tot[33];
char a[1000010],b[1000010],ans[100010];
int main(){
	t=read();
	fr(_,1,t){
		scanf("%s",a+1);
		scanf("%s",b+1);
		n=strlen(a+1);
		m=strlen(b+1);
		fr(i,1,n) cnt[a[i]-'a']++;
		fr(i,1,m) tot[b[i]-'a']++;
		if(n>2){
			fr(i,0,25) cnt[i]&=1;
		}
		if(m>2){
			fr(i,0,25) tot[i]&=1;
		}
		n=m=0;
		fr(i,0,25) n+=cnt[i];
		fr(i,0,25) m+=cnt[i];
		if(n!=m) ans[_]='0';
		else if(n==2){
			ans[_]='1'; 
			bl ck1=0,ck2=0;
			fr(i,0,25) if(cnt[i]==2) ck1=1;
			fr(i,0,25) if(tot[i]==2) ck2=1;
			if(ck1^ck2) ans[_]='0';
			else if(!ck1&&!ck2){
				fr(i,0,25) if(cnt[i]!=tot[i]) ans[_]='0';
			}
		}
		else{
			ans[_]='1';
			fr(i,0,25) if(cnt[i]!=tot[i]) ans[_]='0';
		}
		fr(i,0,25) cnt[i]=tot[i]=0;
	}
	fr(i,1,t) pc(ans[i]);
} 