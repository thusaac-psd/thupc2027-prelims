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
int n,m,s,fa[300002];
ll w[300002],x[300002],y[300002],ans;
vector<int>g[300002],gg[300002];
bool viss[300002],visq[300002],q[300002],ok[300002];
struct e{
	int x,y;
	ll w;
};
inline bool cmp(e x,e y){
	return x.w>y.w;
}
vector<e>E;
inline void dfs(int pos){
	if(viss[pos])return;
	viss[pos]=true;
	for(int i:g[pos])dfs(i);
}
inline void dfsq(int pos){
	if(visq[pos])return;
	visq[pos]=true;
	for(int i:gg[pos])dfsq(i);
}inline int findf(int x){
	return fa[x]==x?x:(fa[x]=findf(fa[x]));
}
int main() {
	F(adsf,1,1){
		n=read(),m=read();ans=0;
		F(i,1,n){
			g[i].clear();gg[i].clear();viss[i]=visq[i]=q[i]=false;fa[i]=i;
		}fa[n+1]=n+1;
		F(i,1,m){
			x[i]=read(),y[i]=read();w[i]=read();
			g[x[i]].push_back(y[i]);
			gg[y[i]].push_back(x[i]);
		}
		cin>>s;
		F(advsf,1,read()){
			q[read()]=true;
		}
		dfs(s);
		F(i,1,n)if(q[i])dfsq(i);
		F(i,1,n){
			ok[i]=(viss[i]&&visq[i]);
			if(q[i]&&ok[i]){
				E.push_back({i,n+1,2000000000});
				ans+=2000000000;
			}
		}
		F(i,1,m){
			if(ok[x[i]]&&ok[y[i]]){
				E.push_back({x[i],y[i],w[i]});
				ans+=w[i];
			}
		}
		E.push_back({n+1,s,0});
		sort(E.begin(),E.end(),cmp);
		for(auto t:E){
			if(findf(t.x)!=findf(t.y)){
				fa[findf(t.x)]=findf(t.y);
				ans-=t.w;
			}
		}
		write(ans,'\n');
	}
	return 0;
}

