#include<bits/stdc++.h>
#define ll long long
#define pli pair<ll,int>
#define fr first
#define sc second
#define mp make_pair
using namespace std;
const int N=2000005;
int n,a[N];
vector<int> g[N];
ll ans,dp[N],dp2[N];
void dfs(int x,int fa){
	vector<pli> ve1={},ve2={};
	for(int v:g[x]){
		if(v==fa) continue;
		dfs(v,x);
		ll num1=0,num2=0;
		if(a[v]>0) num1=a[v]+dp2[v],num2=dp2[v];
		else num1=dp2[v],num2=-a[v]+dp2[v];
		ve1.push_back(mp(num1,v));
		ve2.push_back(mp(num2,v));
	}
	sort(ve1.begin(),ve1.end());
	sort(ve2.begin(),ve2.end());
	ll num1=0,num2=0;
	for(int i=0;i+1<(int)ve1.size();i++) ans-=ve1[i].fr;
	for(int i=0;i+1<(int)ve2.size();i++) ans-=ve2[i].fr;
	if((int)ve1.size()>=2) num1+=ve1[(int)ve1.size()-2].fr;
	if((int)ve2.size()>=2) num2+=ve2[(int)ve2.size()-2].fr;
	ll s1=0,s2=0;
	if((int)ve1.size()>=1) s1+=ve1[(int)ve1.size()-1].fr;
	if((int)ve1.size()>=2) s1-=ve1[(int)ve1.size()-2].fr;
	if((int)ve2.size()>=1) s2+=ve2[(int)ve2.size()-1].fr;
	if((int)ve2.size()>=2) s2-=ve2[(int)ve2.size()-2].fr;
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
	ll p=min(s1,s2);
	num1+=p,num2+=p;
	s1-=p,s2-=p;
	if(p&&ve1[(int)ve1.size()-1].sc==ve2[(int)ve2.size()-1].sc){
		int fr=ve1[(int)ve1.size()-1].sc;
		ll pp=dp2[fr]-dp[fr];
		pp=min(pp,p);
		if((int)ve1.size()>=2) pp=min(pp,ve1[(int)ve1.size()-1].fr-ve1[(int)ve1.size()-2].fr);
		if((int)ve2.size()>=2) pp=min(pp,ve2[(int)ve2.size()-1].fr-ve2[(int)ve2.size()-2].fr);
		if(a[x]>0) dp[x]=num2-pp;
		else dp[x]=num1-pp;
	}else{
		if(a[x]>0) dp[x]=num2;
		else dp[x]=num1;
	}
	if(s1){
		ans+=s1;
		num1+=s1;
		num2+=s1;
		s1=0;
	}
	if(s2){
		ans+=s2;
		num1+=s2;
		num2+=s2;
		s2=0;
	}
	if(a[x]>0) dp2[x]=num2;
	else dp2[x]=num1;
//	cout<<' '<<x<<' '<<ans<<' '<<dp[x]<<' '<<dp2[x]<<endl;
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
		ans-=dp2[1]-dp[1];
		printf("%lld\n",ans);
	}
}
/*
1
5
0 1 0 1 -1
1 2
1 3
3 4
3 5
*/