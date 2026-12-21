#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2000005;
int n,a[N];
vector<int> g[N];
ll ans,dp[N];
void dfs(int x,int fa){
	vector<ll> ve1={},ve2={};
	for(int v:g[x]){
		if(v==fa) continue;
		dfs(v,x);
		ll num1=0,num2=0;
		if(a[v]>0) num1=a[v]+dp[v],num2=dp[v];
		else num1=dp[v],num2=-a[v]+dp[v];
		ve1.push_back(num1);
		ve2.push_back(num2);
	}
	sort(ve1.begin(),ve1.end());
	sort(ve2.begin(),ve2.end());
	ll num1=0,num2=0;
	for(int i=0;i+1<(int)ve1.size();i++) ans-=ve1[i];
	for(int i=0;i+1<(int)ve2.size();i++) ans-=ve2[i];
	if((int)ve1.size()>=2) num1+=ve1[(int)ve1.size()-2];
	if((int)ve2.size()>=2) num2+=ve2[(int)ve2.size()-2];
	ll s1=0,s2=0;
	if((int)ve1.size()>=1) s1+=ve1[(int)ve1.size()-1];
	if((int)ve1.size()>=2) s1-=ve1[(int)ve1.size()-2];
	if((int)ve2.size()>=1) s2+=ve2[(int)ve2.size()-1];
	if((int)ve2.size()>=2) s2-=ve2[(int)ve2.size()-2];
	if(a[x]-num1+num2>0){
		ll p=min(a[x]-num1+num2,s1);
		num1+=p;
		s1-=p;
	}
	if(a[x]-num1+num2<0){
		ll p=min(-(a[x]-num1+num2),s2);
		num2+=p;
		s2-=p;
	}
	ll p=min(s1,s2);
	num1+=p,num2+=p;
	s1-=p,s2-=p;
	if(a[x]-num1+num2>0){
		ll p=a[x]-num1+num2;
		ans+=p;
		num1+=p;
	}
	if(a[x]-num1+num2<0){
		ll p=-(a[x]-num1+num2);
		ans+=p;
		num2+=p;
	}
	if(a[x]>0) dp[x]=num2;
	else dp[x]=num1;
	return;
}
int main(){
	int T;
	scanf("%d",&T);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=n;i++) g[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		printf("%lld\n",ans);
	}
}