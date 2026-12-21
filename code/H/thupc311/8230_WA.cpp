#include<bits/stdc++.h>
#define bs basic_string
#define pa pair<int,int>
#define fi first
#define se second
#define int long long
using namespace std;
int read(){
	int x;scanf("%lld",&x);
	return x;
}
int n,a[2000005],dp[2000005],ans;
bs<int>v[2000005];
pa operator+(pa a,int x){
	if(x>=a.fi)return {x,a.fi};
	if(x>=a.se)return {a.fi,x};
	return a;
}
void dfs(int x,int f){
	pa A={0,0},B={0,0};
	for(auto y:v[x]){
		if(y==f)continue;
		dfs(y,x);
		ans-=2*dp[y]-a[y];
		A=A+dp[y];
		B=B+(dp[y]-a[y]);
	}
	int w=A.se-B.se;
	ans+=A.se+B.se;
	ans+=abs(a[x]-w);
	if(w>a[x])dp[x]=A.se;
	else dp[x]=A.se+a[x]-w; 
	int C=min(max(0ll,A.fi-dp[x]),max(0ll,B.fi-(dp[x]-a[x])));
	ans+=max(0ll,A.fi-dp[x])+max(0ll,B.fi-(dp[x]-a[x])); 
	dp[x]+=C;
//	cout<<x<<" "<<A.fi<<' '<<B.fi<<" "<<ans<<endl;
}
void solve(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read(),v[i].clear();
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		v[x]+=y;v[y]+=x;
	}
	ans=0;
	dfs(1,0);
	printf("%lld\n",ans);
}
signed main(){
	int t=read();
	while(t--)solve();	
}