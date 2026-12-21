#include<bits/stdc++.h>
#define IOS cin.tie(0),cout.tie(0),ios::sync_with_stdio(0)
#define ll long long
#define db double
#define pb push_back
#define eb emplace_back
#define MS(x,y) memset(x,y,sizeof(x))
#define MC(x,y) memcpy(x,y,sizeof(x))
#define PLL pair<ll,ll>
#define PII pair<int,int>
#define Tp template<typename T>
#define Ts template<typename T,typename ...args>
#define lb(x) ((x)&(-x))
using namespace std;
const int N=1e5+20,M=1e5+20;
const ll INF=1ll<<60,mod=998244353;
namespace H_H_READ{
	char Buf[1<<23],*P1=Buf,*P2=Buf;
	#define gc() (P1==P2&&(P2=(P1=Buf)+fread(Buf,1,1<<23,stdin),P1==P2)?EOF:*P1++)
	Tp inline void read(T &o){
		bool f=0;o=0;int ch=gc();
		while(!isdigit(ch)) f=ch=='-',ch=gc();
		while(isdigit(ch)) o=(o<<1)+(o<<3)+(ch^48),ch=gc();
		if(f) o=-o;
	}
	Tp inline void Write(T o){
		if(o<0) putchar('-'),o=-o;
		if(o>9) Write(o/10);
		putchar(o%10+'0');
	}
	Tp inline void write(T o,char ch='\n'){Write(o);putchar(ch);}
	Ts inline void read(T &x,args&... y){read(x),read(y...);}
	Ts inline void write(T x,args... y){write(x,' '),write(y...);}	
}using H_H_READ::read;using H_H_READ::write;
namespace H_H{
	__int128 abs(__int128 x){ return (x<0)?-x:x;}
	struct vec{
		__int128 x,y;
		vec(){ x=y=0;}
		vec(__int128 _x,__int128 _y){ x=_x,y=_y;}
		void input(){ read(x,y);}
		vec operator + (const vec &xx) const{
			return vec(x+xx.x,y+xx.y);
		}
		vec operator - (const vec &xx) const{
			return vec(x-xx.x,y-xx.y);
		}
		__int128 operator * (const vec &xx) const{
			return x*xx.y-xx.x*y;
		}
	}p[4],q[4],a,b;
	__int128 ss[4],tt[4],kk[4];
	void solve(){
		for(int i=1;i<4;i++) p[i].input();
		for(int i=1;i<4;i++){
			q[i].input();
			q[i]=q[i]-p[1];
		}
		a=p[3]-p[1];b=p[2]-p[1];
		// cerr<<(ll)a.x<<" "<<(ll)a.y<<" "<<(ll)b.x<<" "<<(ll)b.y<<"\n";
		for(int i=1;i<=3;i++){
			vec k=q[i];
			if(!(a*b) || (k*b)%(a*b)!=0) return puts("No"),void();
			__int128 s=(k*b)/(a*b),t=0;
			if(b.y){
				if((k.y-s*a.y)%b.y!=0) return puts("No"),void();
				t=(k.y-s*a.y)/b.y;
			}
			else{
				// assert(b.x!=0);
				if((k.x-s*a.x)%b.x!=0) return puts("No"),void();
				t=(k.x-s*a.x)/b.x;
			}
			ss[i]=s,tt[i]=t;
			// cerr<<(ll)i<<" "<<(ll)s<<" "<<(ll)t<<" ";
			__int128 now=1;
			s=(s%3+3)%3;
			if(s==0) now=1;
			if(s==1) now=3;
			if(s==2) now=2;
			now=(now+t%3+3-1)%3+1;
			// cerr<<(ll)now<<"\n";
			if(now!=i) return puts("No"),void();
		}
		if(ss[1]==ss[2] && ss[2]==ss[3]) return puts("No"),void();
		if(tt[1]==tt[2] && tt[2]==tt[3]) return puts("No"),void();
		kk[1]=abs(ss[1]-ss[2])+abs(tt[1]-tt[2]);
		kk[2]=abs(ss[1]-ss[3])+abs(tt[1]-tt[3]);
		kk[3]=abs(ss[2]-ss[3])+abs(tt[2]-tt[3]);
		sort(kk+1,kk+1+3);
		if(kk[1]!=1 || kk[2]!=1 || kk[3]!=2) return puts("No"),void();
		puts("Yes");
	}
	int main(){
		int TT=1;cin>>TT;
		while(TT--) solve();
		return 0;
	}
}
int main(){
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);
	// IOS;
	H_H::main();
	return 0;
}
//run(){ g++ $1.cpp -o $1 -std=c++14 -O2 -Wall -Wextra -Wconversion -Wshadow && ./$1;}
//g++ 1.cpp -o 1 -std=c++14 "-Wl,--stack=1234567890" -O2 -Wall -Wextra -Wconversion -Wshadow
//-fsanitize=address,undefined,memory -D_GLIBCXX_DEBUG
//chk(){ g++ $1.cpp -o $1 -std=c++14 -g -fsanitize=address,undefined -Wall -Wextra -Wconversion -Wshadow && ./$1;}
//check(){ /usr/bin/time -f "%Us %MKB" ./$1;}