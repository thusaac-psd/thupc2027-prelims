#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
inline int read(){
	int x=0,y=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') y=-1;
		ch=getchar(); 
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch^48);
		ch=getchar();
	} 
	return x*y;
} 
const int INF=2e18; 
int n,q,c[100010],t[100010];
bool flag[100010]; 
vector<int> vec[100010];
priority_queue<pii,vector<pii>,greater<pii>> pq;
void calc(){
	while(!pq.empty()) pq.pop(); 
	for(int i=0;i<=n;i++){
		flag[i]=0;
		vec[i].clear();
	}
	for(int i=1;i<=n;i++){
		if(c[i]<n){
			vec[c[i]].push_back(i);
		}
	}
	for(int i=n-1;i>=0;i--){
		for(auto x:vec[i]){
			flag[x]=1;
			pq.push({t[x],x});
		}
		while(pq.size()>n-i){
			pii N=pq.top();
			pq.pop();
			flag[N.second]=0;
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++){
		if(!flag[i]){
			ans=max(ans,t[i]);
		}
	}
	printf("%lld\n",(ans==INF)?-1:ans);
	return;
}
void solve(){
	n=read(),q=read();
	for(int i=1;i<=n;i++){
		c[i]=read(),t[i]=read();
		if(t[i]==-1) t[i]=INF; 
	} 
	calc();
	while(q--){
		int id=read();
		c[id]=read(),t[id]=read();
		if(t[id]==-1) t[id]=INF; 
		calc();
	} 
	return;
} 
signed main(){
	int T=1;
	while(T--) solve();
	return 0;
}