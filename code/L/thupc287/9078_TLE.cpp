#include<bits/stdc++.h>
using namespace std;
const int N=2005,mod=1e9+7;
#define ll long long
int t,n,k,sum,cul[N];
int u,v,dis[N][N],res;
vector<int> g[N];
ll pw[N],c,ans,a[N];
void bfs(){
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) dis[i][j]=-1;
	queue<int> q;
	for(int i=1;i<=n;i++){
		q.push(i);dis[i][i]=0;
		while(!q.empty()){
			u=q.front();q.pop();
			for(int v:g[u]){
				if(dis[i][v]==-1){
					dis[i][v]=dis[i][u]+1;
					q.push(v);
				}
			}
		}
	}
}
void init(){
	pw[0]=1;
	for(int i=1;i<=2001;i++) pw[i]=pw[i-1]*2%mod;
}
bool check(int x,int y){
	if(a[x]!=a[y]) return (a[x]<a[y]);
	return x<y;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>t;
	init();
	while(t--){
		cin>>n>>k;
		for(int i=1;i<=n;i++) g[i].clear();
		for(int i=1;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i=1;i<=n;i++) cin>>a[i];
		bfs();
		ans=n;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(abs(a[i]-a[j])==dis[i][j]+k) ans++;
		if(k>0||(k&1)){cout<<ans<<'\n';continue;}
		c=(-k)/2;
		for(int i=1;i<=n;i++){
			sum=0;
			for(int j=1;j<=n;j++)
				if(a[j]-dis[i][j]==a[i]-2*c) cul[++sum]=j;
			for(int j=1;j<=sum;j++){
				if(!check(i,cul[j])) continue;
				//if(i==1) cout<<"lol"<<j<<'\n';
				res=0;
				for(int l=1;l<=sum;l++){
					if(!check(i,cul[l])||!check(cul[l],cul[j])) continue;
					if(dis[i][cul[l]]+dis[cul[j]][cul[l]]==dis[i][cul[j]]+2*c) res++;
				}
				ans=(ans+pw[res]-1+mod)%mod;
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
} 