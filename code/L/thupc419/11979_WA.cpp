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
inline int addmod(int x){
	return (x>=p)?x-p:x;
}
int n,k,ans2,dis[2010][2010],a[2010],ans,pw[2010]; 
vector<int> e[2010];
bitset<2010> B[2010]; 
void dfs(int u,int fa,int rt){
	for(auto v:e[u]){
		if(v==fa) continue;
		dis[rt][v]=dis[rt][u]+1;
		dfs(v,u,rt);
	} 
	return;
}
int cnt;
void dfs2(int u,int fa,int rt){
	if(dis[rt][u]-a[u]==dis[rt][rt]-a[rt]) cnt++;
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs2(v,u,rt);
	} 
	if(cnt>=4){
		ans2=addmod(ans2+pw[cnt-2]);
		ans2=addmod(ans2-(cnt-1)+p);
	}
	if(dis[rt][u]-a[u]==dis[rt][rt]-a[rt]) cnt--;
	return;
}
void init(){
	ans=ans2=0;
	for(int i=1;i<=n;i++){
		e[i].clear();
		for(int j=1;j<=n;j++) B[i][j]=0;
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
	if(k==0){
		for(int i=1;i<=n;i++){
			dfs2(i,i,i);
		}
		ans=(ans+(ans2>>1))%p;
	} 
	printf("%lld\n",ans%p); 
	return;
} 
signed main(){
	pw[0]=1;
	for(int i=1;i<=2000;i++) pw[i]=addmod(pw[i-1]<<1);
	int T=read();
	while(T--) solve();
	return 0;
}