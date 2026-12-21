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
//#define Tp template<typename T>
//#define Ts template<typename T,typename ...args>
#define lb(x) ((x)&(-x))
using namespace std;
const int N=1e5+20,M=1e5+20;
const ll INF=1ll<<60,mod=998244353;
namespace H_H{
	struct vec{
		ll x,y;
		vec(){ x=y=0;}
		vec(ll _x,ll _y){ x=_x,y=_y;}
		void input(){ cin>>x>>y;}
		vec operator + (const vec &xx) const{
			return vec(x+xx.x,y+xx.y);
		}
		vec operator - (const vec &xx) const{
			return vec(x-xx.x,y-xx.y);
		}
		ll operator * (const vec &xx) const{
			return x*xx.y-xx.x*y;
		}
	}p[4],q[4],a,b;
	void solve(){
		for(int i=1;i<4;i++) p[i].input();
		for(int i=1;i<4;i++){
			q[i].input();
			q[i]=q[i]-p[1];
		}
		a=p[3]-p[1];b=p[2]-p[1];
		// cerr<<a.x<<" "<<a.y<<" "<<b.x<<" "<<b.y<<"\n";
		for(int i=1;i<=3;i++){
			vec k=q[i];
			if(!(a*b) || (k*b)%(a*b)!=0) return cout<<"No\n",void();
			ll s=(k*b)/(a*b),t=0;
			if(b.y){
				if((k.y-s*a.y)%b.y!=0) return cout<<"No\n",void();
				t=(k.y-s*a.y)/b.y;
			}
			else{
				assert(b.x!=0);
				if((k.x-s*a.x)%b.x!=0) return cout<<"No\n",void();
				t=(k.x-s*a.x)/b.x;
			}
			// cerr<<i<<" "<<s<<" "<<t<<" ";
			ll now=1;
			s=(s%3+3)%3;
			if(s==0) now=1;
			if(s==1) now=3;
			if(s==2) now=2;
			now=(now+t%3+3-1)%3+1;
			// cerr<<now<<"\n";
			if(now!=i) return cout<<"No\n",void();
		}
		cout<<"Yes\n";
	}
	int main(){
		int T=1;cin>>T;
		while(T--) solve();
		return 0;
	}
}
int main(){
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);
	IOS;H_H::main();
	return 0;
}
//run(){ g++ $1.cpp -o $1 -std=c++14 -O2 -Wall -Wextra -Wconversion -Wshadow && ./$1;}
//g++ 1.cpp -o 1 -std=c++14 "-Wl,--stack=1234567890" -O2 -Wall -Wextra -Wconversion -Wshadow
//-fsanitize=address,undefined,memory -D_GLIBCXX_DEBUG
//chk(){ g++ $1.cpp -o $1 -std=c++14 -g -fsanitize=address,undefined -Wall -Wextra -Wconversion -Wshadow && ./$1;}
//check(){ /usr/bin/time -f "%Us %MKB" ./$1;}