#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define LL __int128
#define ull unsigned ll
using namespace std;
inline ll read(){
	ll res=0ll,f=1;
	char c;
	for(;(c=getchar())<'0'||c>'9';c=='-'?f=-f:0);
	while(c>='0' && c<='9') res=(res<<1) + (res<<3) + c-'0',c=getchar();
	return res*f;
}
inline ll Max(ll x,ll y){return x>y?x:y;}
inline ll Min(ll x,ll y){return x<y?x:y;}
inline void cmax(auto &x,auto y){x=Max(x,y);}
inline void cmin(auto &x,auto y){x=Min(x,y);}

/*-----------------*/

int main(){
	printf("Mirror");
	return 0;
}