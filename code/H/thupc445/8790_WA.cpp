#include<bits/stdc++.h>
#define pb push_back
#define int long long
#define pii pair<int,int>
using namespace std;
const int N=2e6+5;
int T,tt,n,a[N],deg[N],ans,tag1,tag2,vis[N];
int tim1[N],tim2[N],C;
vector<int>G[N];
priority_queue<pii,vector<pii>,greater<pii>>Q1,Q2;
inline void init(){
	for(int i=1;i<=n;++i) G[i].clear(),vis[i]=tim1[i]=tim2[i]=deg[i]=0;
	while(Q1.size()) Q1.pop();
	while(Q2.size()) Q2.pop();
	tag1=tag2=ans=C=0;
}
inline void add(int x);
inline void del(int x){
	++C;
	for(auto v:G[x]) if(!vis[v]){
		if(a[x]>0) a[v]-=tag1-tim1[v],tim1[v]=tag1;
		else if(a[x]<0) a[v]+=tag2-tim2[v],tim2[v]=tag2;
		if(--deg[v]==1) add(v);
	}
	vis[x]=1;
}
inline void add(int x){
	// cerr<<x<<" "<<a[x]<<" "<<tag1<<" "<<tag2<<"\n";
	if(a[x]<0) Q2.push({-a[x]+tag2,x}),a[x]+=tag2-tim2[x],tim2[x]=tag2;
	else if(a[x]>=0) Q1.push({a[x]+tag1,x}),a[x]-=tag1-tim1[x],tim1[x]=tag1;
	// else del(x);
}
inline void solve(){
	cin>>n,init();
	for(int i=1;i<=n;++i) cin>>a[i];
	for(int u,v,i=1;i<n;++i)
		cin>>u>>v,++deg[u],++deg[v],G[u].pb(v),G[v].pb(u);
	if(n==1) return cout<<abs(a[1])<<"\n",void();
	// if(tt!=6) return;
	for(int i=1;i<=n;++i) if(deg[i]==1) add(i);
	while((Q1.size()||Q2.size())&&C<n-2){
		if(Q1.size()){
			auto [val,x]=Q1.top();Q1.pop();
			// cerr<<x<<"\n";
			ans+=a[x]-(tag1-tim1[x]),tag1+=a[x]-(tag1-tim1[x]),del(x);
			// cerr<<ans<<"\n";
		}
		else{
			auto [val,x]=Q2.top();Q2.pop();
			// cerr<<x<<"\n";
			ans+=-a[x]-(tag2-tim2[x]),tag2+=-a[x]-(tag2-tim2[x]),del(x);
			// cerr<<ans<<"\n";
		}
	}
	int x,y;
	// cerr<<Q1.size()<<" "<<Q2.size()<<"\n";
	assert(Q1.size()+Q2.size()==2);
	if(Q1.size()) x=Q1.top().second,Q1.pop();
	else x=Q2.top().second,Q2.pop();
	if(Q1.size()) y=Q1.top().second,Q1.pop();
	else y=Q2.top().second,Q2.pop();
	// cerr<<tag1<<" "<<tag2<<" "<<tim1[x]<<" "<<tim2[x]<<" "<<tim1[y]<<" "<<tim2[y]<<"\n";
	// cerr<<x<<" "<<y<<" "<<a[x]<<" "<<a[y]<<"\n";
	a[x]+=(tim1[x]-tag1)+(tag2-tim2[x]);
	a[y]+=(tim1[y]-tag1)+(tag2-tim2[y]);
	// cerr<<x<<" "<<y<<" "<<a[x]<<" "<<a[y]<<"\n";
	if(a[x]>=0&&a[y]>=0) ans+=max(a[x],a[y]);
	else if(a[x]<=0&&a[y]<=0) ans+=max(-a[x],-a[y]);
	else ans+=abs(a[x])+abs(a[y]);
	cout<<ans<<"\n";
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	for(tt=1;tt<=T;++tt) solve();
}