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
const int N=2e5+10;
int T,n,X,Y,m,Fn; ll a[N],sum;
vector<int> cnt[80][80];
struct P{int x,y; ll k;}p[N];
vector<vector<int> > ans;
inline int solve(int X,int Y){
	if(X<0||Y<0) return Fn=1,0;
	// printf("%d %d\n",X,Y);
	if(Fn) return 0;
	if(cnt[X][Y].empty()){
		int Fx=0,Fy=0;
		for(int i=0;i<=Y;i++)
			if(!cnt[X][i].empty()) Fx=1;
		for(int i=0;i<=Y;i++)
			if(!cnt[i][Y].empty()) Fy=1;
		if(Fx){
			int A=solve(X,Y-1),B=solve(X,Y-1),C=solve(X,Y-1);
			if(Fn) return 0;
			ans.push_back({A,B,C});
			return Min(A,Min(B,C));
		}
		else if(Fy){
			int A=solve(X-1,Y),B=solve(X-1,Y);
			if(Fn) return 0;
			ans.push_back({A,B});
			return Min(A,B);
		}
		if(X){
			int A=solve(X-1,Y),B=solve(X-1,Y);
			if(Fn) return 0;
			ans.push_back({A,B});
			return Min(A,B);
		}
		int A=solve(X,Y-1),B=solve(X,Y-1),C=solve(X,Y-1);
		if(Fn) return 0;
		ans.push_back({A,B,C});
		return Min(A,Min(B,C));
	}
	int A=cnt[X][Y].back();
	cnt[X][Y].pop_back();
	return A;
}
inline void solve(){
	n=m=read();sum=0,Fn=0;
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++){
		p[i].x=p[i].y=0,sum+=a[i];
		while((a[i]%2)==0) a[i]/=2,p[i].x++;
		while((a[i]%3)==0) a[i]/=3,p[i].y++;
		p[i].k=a[i];
		// printf("%d %d\n",p[i].x,p[i].y);
	}
	for(int i=1;i<=n;i++)
		if(p[1].k!=p[i].k)
			return printf("No\n"),void();
	sum/=p[1].k,X=Y=0;
	while((sum%2)==0) sum/=2,X++;
	while((sum%3)==0) sum/=3,Y++;
	if(sum!=1) return !printf("No\n"),void();
	for(int i=1;i<=n;i++)
		if(p[i].x>X||p[i].y>Y)
			return printf("No\n"),void();
	for(int i=0;i<=X;i++)
	for(int j=0;j<=Y;j++) cnt[i][j].clear();
	for(int i=1;i<=n;i++) cnt[p[i].x][p[i].y].push_back(i);
	ans.clear(); solve(X,Y);
	if(Fn) return printf("No\n"),void();
	printf("Yes\n%d\n",ans.size());
	for(auto x:ans){
		printf("%d ",x.size());
		for(auto y:x) printf("%d ",y);
		putchar('\n');
	}
}
int main(){
	T=read();
	while(T--) solve();
	return 0;
}