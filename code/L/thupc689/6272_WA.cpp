#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2005;
const int MOD=1e9+7;
int n;
int k;
int a[N];
vector<int> adj[N];
int dist[N][N];
bitset<N> bs[N];
void dijst(){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) dist[i][j]=-1;
		queue<int> q;
		q.push(i);
		dist[i][i]=0;
		while(!q.empty()){
			int u=q.front();
			q.pop();
			for(int v:adj[u]){
				if(dist[i][v]==-1) {
					dist[i][v]=dist[i][u] + 1;
					q.push(v);
				}
			}
		}
	}
	return ;
}
bool cmp(int x,int y){
	return a[x]>a[y];
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++){
		adj[i].clear();
		bs[i].reset();
	}
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	for(int i=1;i<=n;i++) cin>>a[i];
	
	dijst();
	
	int ans=n;
	if(k>0){
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(abs(a[i]-a[j]) == dist[i][j]+k) ans++;
			}
		}
		cout<<ans<<'\n';
	}else{
		int c=-k;
		if(c>=n){
			cout<<n<<'\n';
			return ;
		}else if(c%2==1){
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					if(abs(a[i]-a[j]) == dist[i][j]-c){
						ans++;
					}
				}
			}
		}else if(c==0){
			vector<int> out[N];
			for(int i=1;i<=n;i++){
				for(int j=1;j<=n;j++){
					if (i!=j && a[j]>a[i] && a[j]-a[i]==dist[i][j]){
						out[i].push_back(j);
					}
				}
			}
			int p[N];
			int dp[N];
			for(int i=1;i<=n;i++){
				p[i]=i;
				dp[i]=1;
			}
			sort(p+1,p+1+n,cmp);
			for(int u:p){
				for(int v:out[u]){
					dp[u]=(dp[u]+dp[v])%MOD;
				}
			}
			int ans_k0=0;
			for(int i=1;i<=n;i++) {
				ans_k0=(ans_k0+dp[i])%MOD;
			}
			cout<<ans_k0<<'\n';
			return ;
		}else{
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					if(abs(a[i]-a[j])==dist[i][j]-c){
						bs[i][j]=1;
						bs[j][i]=1;
						ans++;
					}
				}
			}
			
			long long tri=0;
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					if(bs[i][j]){
						tri+=(bs[i]&bs[j]).count();
					}
				}
			}
			ans=(ans+tri/3)%MOD;
		}
	}
	cout<<ans%MOD<<"\n";
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}