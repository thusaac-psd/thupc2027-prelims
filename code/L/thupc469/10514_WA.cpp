#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define i1 __int128
#define fr(i,x,n) for(int i=x;i<=n;i++)
#define rf(i,n,x) for(int i=n;i>=x;i--)
#define int ll
const int N=1e6+10,p=998244353;
vector<int>e[N],g[N];
int a[N],d[N],ft[N][22];
void dfs(int x,int fa){
	d[x]=d[fa]+1,ft[x][0]=fa;
	for(int y:g[x]){
		if(y!=fa)dfs(y,x);
	}
}
int lca(int x,int y){
	if(d[x]<d[y])swap(x,y);
	int t=d[x]-d[y];
	for(int i=0;i<=20;i++){
		if(t&(1<<i))x=ft[x][i];
	}
	if(x==y)return x;
	rf(i,20,0){
		if(ft[x][i]!=ft[y][i])x=ft[x][i],y=ft[y][i];
	}
	return ft[x][0];
}
int dis(int x,int y){
	return d[x]+d[y]-d[lca(x,y)]*2;
}
void man(){
	int n,k,x,y;
	cin>>n>>k;
	for(int i=1;i<=n;i++)e[i].clear(),g[i].clear();
	for(int i=1;i<n;i++){
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	for(int i=1;i<=n;i++)cin>>a[i];
	dfs(1,0);
	for(int j=1;j<=20;j++){
		fr(i,1,n)ft[i][j]=ft[ft[i][j-1]][j-1];
	}
	unordered_set<int>st;
	fr(i,1,n){
		fr(j,i,n){
			if(abs(a[i]-a[j])==dis(i,j)+k){
				e[i].push_back(j);
				e[j].push_back(i);
				st.insert(i);
				st.insert(j);
//				cerr<<i<<"  "<<j<<"\n";
			}
		}
	}
	if(st.size()>30)cout<<1/0;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T=1;
	cin>>T;
	while(T--)man();
	return 0;
}