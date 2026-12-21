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
int n,q,id[100002],len;
ll c[100002],t[100002];
pair<ll,ll> p[200003];
ll cc[100002],tt[100002];
multiset<ll>C[200003];
ll mmax[1000002],sum[1000002];
#define mid ((l+r)>>1)
inline void ins(int pos,int l,int r,int q,ll v,int d){
	if(l==r){
		if(d==1){
		C[l].insert(v);
		++sum[pos];
		}else{
			C[l].erase(C[l].find(v));
			--sum[pos];
		}
		if(C[l].size())mmax[pos]=*--C[l].end();
		else mmax[pos]=-114514;
		return;
	}
	if(q<=mid)ins(pos<<1,l,mid,q,v,d);
	else ins(pos<<1|1,mid+1,r,q,v,d);
	mmax[pos]=max(mmax[pos<<1],mmax[pos<<1|1]-sum[pos<<1]);
	sum[pos]=sum[pos<<1]+sum[pos<<1|1];
}
inline int query(int pos,int l,int r,ll pre){
	if(l==r)return l;
	if(mmax[pos<<1|1]>pre+sum[pos<<1])return query(pos<<1|1,mid+1,r,pre+sum[pos<<1]);
	else return query(pos<<1,l,mid,pre);
}
inline ll query(){
	int temp=query(1,1,len,0);
	ll res=p[temp].first;
	if(res==2e18)return -1;
	return res;
}
int main() {
	cin>>n>>q;
	F(i,1,n){
		read(c[i]);read(t[i]);
		if(t[i]==-1)t[i]=2e18;
		p[i]=make_pair(t[i],c[i]);
	}
	F(i,1,q){
		read(id[i]);read(cc[i]);read(tt[i]);
		if(tt[i]==-1)tt[i]=2e18;
		p[i+n]=make_pair(tt[i],cc[i]);
	}
	sort(p+1,p+n+q+2);
	len=unique(p+1,p+n+q+2)-p-1;
	F(i,1,n){
		int q=lower_bound(p+1,p+len+1,make_pair(t[i],c[i]))-p;
		ins(1,1,len,q,c[i],1);
	}
	write(query(),'\n');
	F(ii,1,q){
		int i=id[ii];
		int q=lower_bound(p+1,p+len+1,make_pair(t[i],c[i]))-p;
		ins(1,1,len,q,c[i],-1);
		c[i]=cc[ii];
		t[i]=tt[ii];
		q=lower_bound(p+1,p+len+1,make_pair(t[i],c[i]))-p;
		ins(1,1,len,q,c[i],1);
	write(query(),'\n');
	}
	return 0;
}

