#include<bits/stdc++.h>
#define ll long long
#define mxn 200003
#define md 1000000007
#define pb push_back
#define mkp make_pair
#define ld long double
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
inline int read(){
	int x=0;bool flag=true;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')flag=false;ch=getchar();}
	while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return flag?x:-x;
}
int n,m,l,r;
char s[mxn];
signed main(){
	cin>>n,m=(n+1)>>1;
	cout<<m<<'\n';
	rep(i,1,m)cout<<i<<' '<<i+m-1<<'\n';
	fflush(stdout);
	scanf("%s",s+1);
	l=1,r=n;
	rep(i,1,m)if(s[i]=='1'){
		l=max(l,i);
		r=min(r,i+m-1);
	}
	cout<<(s[1]=='1'?l:r);
	return 0;
}