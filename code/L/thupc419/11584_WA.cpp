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
const int p=1e9+7;
int n,k,dis[2010][2010],a[2010],ans; 
vector<int> e[2010],S[2010];
bitset<2010> B[2010]; 
void dfs(int u,int fa,int rt){
	for(auto v:e[u]){
		if(v==fa) continue;
		dis[rt][v]=dis[rt][u]+1;
		dfs(v,u,rt);
	} 
	return;
}
void init(){
	for(int i=1;i<=n;i++){
		e[i].clear();
	}
	return;
}
void solve(){
	init();
	n=read(),k=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;i++) a[i]=read(); 
	for(int i=1;i<=n;i++){
		dfs(i,i,i);
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(i==j) continue;
			B[i][j]=((abs(a[i]-a[j]))==dis[i][j]+k);
		}
	}
	int ans3=0; 
	ans=n;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(abs(a[i]-a[j])==dis[i][j]+k){
				ans++;
				ans3+=(B[i]&B[j]).count();
			}
		}
	}
	ans+=ans3/3;
	printf("%lld\n",ans); 
	return;
} 
signed main(){
	int T=read();
	while(T--) solve();
	return 0;
}