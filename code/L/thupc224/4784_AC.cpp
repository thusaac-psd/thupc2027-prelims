//#include <bits/stdc++.h>
#include <iostream>
#include <iomanip>
#include <math.h>
#include <cmath>
#include <algorithm>
#include <climits>
#include <functional>
#include <cstring>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <vector>
#include <stack>
#include <queue>
#include <deque>
#include <map>
#include <set>
#include <bitset>
#include <complex>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
#define itn int
#define nit int
#define ll long long
#define ms multiset
#define F(i,a,b) for(register int i=a,i##end=b;i<=i##end;++i)
#define UF(i,a,b) for(register int i=a,i##end=b;i>=i##end;--i)
#define re register
#define ri re int
#define il inline
#define pii pair<int,int>
#define cp complex<double>
//#pra gma G CC opti mize(3)
using namespace std;
//using namespace __gnu_pbds;
const double Pi=acos(-1);
namespace fastIO {
	template<class T>
	inline void read(T &x) {
		x=0;
		bool fu=0;
		char ch=0;
		while(ch>'9'||ch<'0') {
			ch=getchar();
			if(ch=='-')fu=1;
		}
		while(ch<='9'&&ch>='0') x=(x*10-48+ch),ch=getchar();
		if(fu)x=-x;
	}
	inline int read() {
		int x=0;
		bool fu=0;
		char ch=0;
		while(ch>'9'||ch<'0') {
			ch=getchar();
			if(ch=='-')fu=1;
		}
		while(ch<='9'&&ch>='0') x=(x*10-48+ch),ch=getchar();
		return fu?-x:x;
	}
	char _n_u_m_[40];
	template<class T>
	inline void write(T x ) {
		if(x==0){
			putchar('0');
			return;
		}
		T tmp = x > 0 ? x : -x ;
		if( x < 0 ) putchar('-') ;
		register int cnt = 0 ;
		while( tmp > 0 ) {
			_n_u_m_[ cnt ++ ] = tmp % 10 + '0' ;
			tmp /= 10 ;
		}
		while( cnt > 0 ) putchar(_n_u_m_[ -- cnt ]) ;
	}
	template<class T>
	inline void write(T x ,char ch) {
		write(x);
		putchar(ch);
	}
}
using namespace fastIO;
#define mod 1000000007
int n,k,I,a[3002],K,cnt[3002];
vector<int>g[3002];
ll ans=0,f[3002];
bool t[3002];
vector<int>sta;
inline void dfs(int pos,int lst){
	sta.push_back(pos);
	if((a[pos]>a[I]||(a[pos]==a[I]&&pos>I))&&a[pos]-a[I]==sta.size()-1+k){
		if(K>=0&&sta.size()>=K+1){
			if(K==0)++cnt[pos];
			else ++cnt[sta[sta.size()-K]];//cerr<<I<<"t"<<pos<<" "<<sta[sta.size()-K]<<'\n';
		}else if(pos!=I){
			++ans;
		}
	}
	for(int i:g[pos])if(i!=lst){
		dfs(i,pos);
	}
	sta.pop_back();
}
inline void solve(int pos,int lst){
	for(int i:g[pos])if(i!=lst){
		solve(i,pos);
	}
	vector<ll>v,pre,suf,c;
	for(int i:g[pos])if(i!=lst){
		
		v.push_back(f[i]);
		c.push_back(i);
	}
	if(K>0){
		
	ll now=1;
	for(int i=0;i<c.size();++i){
		now=now*(cnt[c[i]]+1)%mod;
		pre.push_back(now);
	}
	now=1;
	for(int i=v.size()-1;i>=0;--i){
		now=now*(cnt[c[i]]+1)%mod;
		suf.push_back(now);
	}
	reverse(suf.begin(),suf.end());
	suf.push_back(1);
	f[pos]=(now+mod-1)%mod;
	for(int i=0;i<c.size();++i){
		f[pos]+=f[c[i]]*(i?pre[i-1]:1)%mod*suf[i+1];
		f[pos]%=mod;
	}
	
	
	}else{
		for(auto i:c){
			f[pos]+=f[i];
		}
		f[pos]%=mod;
		if(cnt[pos]&&pos!=I)f[pos]=(f[pos]*2+1)%mod;//cerr<<pos<<" "<<f[pos]<<endl;
	}
	
}
int main() {
	F(adsf,1,read()){
		n=read(),k=read();ans=n;
		F(i,1,n)g[i].clear();
		if(k<=0&&k%2==0)K=-k/2;
		else K=-1;
		F(i,2,n){
			int x=read(),y=read();
			g[x].push_back(y);
			g[y].push_back(x);
		}
		F(i,1,n)a[i]=read();
		F(i,1,n){I=i;
			F(j,1,n)t[j]=false,cnt[j]=0,f[j]=0;
			dfs(i,0);
			if(K>=0)solve(i,0);
			(ans+=f[i])%=mod;//cerr<<f[i]<<" "<<ans<<endl;
		}
		write((ans%mod+mod)%mod,'\n');
	}
	return 0;
}

