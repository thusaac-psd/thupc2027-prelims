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
const int N=1e6+10;
int T,n,m,cnt[30];
char a[N],b[N];
inline void solve(){
	scanf("%s",a+1); n=strlen(a+1);
	scanf("%s",b+1); m=strlen(b+1);
	for(int i=0;i<26;i++) cnt[i]=0;
	for(int i=1;i<=n;i++) cnt[a[i]-'a']++;
	for(int i=1;i<=m;i++) cnt[b[i]-'a']++;
	for(int i=0;i<26;i++)
		if(cnt[i]&1) return putchar('0'),void();
	putchar('1');
}
int main(){
	T=read();
	while(T--) solve();
	return 0;
}