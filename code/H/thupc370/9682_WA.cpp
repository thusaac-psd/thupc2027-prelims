#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define N 2000006
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-'){
			f=-1;
		}
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<1)+(x<<3)+(ch-'0');
		ch=getchar();
	}
	return x*f;
}
int T,n,a[N],f[N],g[N],ans;
vector<int> tr[N];
void dfs(int x,int fa){
	f[x]=g[x]=0;
	int pos=0,neg=0;
	for(auto v : tr[x]){
		if(v==fa){
			continue;
		}
		dfs(v,x);
		pos=max(pos,f[v]);
		neg=max(neg,g[v]);
	}
	ans+=neg+pos;
	if(a[x]>0){
		if(a[x]>=neg){
			if(x==1) ans+=a[x]-neg;
			g[x]=a[x];
			f[x]=0;
		}else{
			g[x]=neg;
			f[x]=a[x]-neg;
		}
	}
	if(a[x]<0){
		if(-a[x]>=pos){
			if(x==1) ans+=-a[x]-pos;
			f[x]=-a[x];
			g[x]=0;
		}else{
			f[x]=pos;
			g[x]=-a[x]-pos;
		}
	}
	if(a[x]==0){
		if(x==1) ans+=abs(pos-neg);
		f[x]=min(pos,neg);
		g[x]=min(pos,neg);
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	T=read();
	while(T--){
		n=read();
		for(int i = 1;i <= n;i++){
			a[i]=read();
		}
		for(int i = 1;i < n;i++){
			int u=read(),v=read();
			tr[u].push_back(v);
			tr[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		cout << ans << endl;
		for(int i = 1;i <= n;i++){
			vector<int> kkkk;
			tr[i].swap(kkkk);
		}
	}
	return 0;
}
