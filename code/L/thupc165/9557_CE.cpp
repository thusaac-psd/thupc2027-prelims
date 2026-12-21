#include<bits/stdc++.h>
#define int long long
using namespace std;

int T,n,ans,a[2005],mi2[2005],dist[2005][2005],cnt[2005];
vector<int>mp[2005];
const int modp=1000000007;

void dfs(int x,int fa,int rot){
	for(auto y:mp[x])if(y!=fa){
		dist[rot][y]=dist[rot][x]+1;dfs(y,x,rot);
	}
}

void dfsEX(int x,int fa,int rot){
	cnt[x]=(x==fa?1:cnt[fa]+(a[rot]-a[x]==dist[rot][x]));
	if(a[rot]-a[x]==dist[rot][x])ans=(ans+mi2[cnt[x]-1])%modp;
	for(auto y:mp[x])if(y!=fa)dfsEX(y,x,rot);
}

signed main(){
	cin.tie()->sync_with_stdio(0);
	cin>>T;
	while(T--){
		cin>>n>>K;ans=0;
		mi2[0]=1;for(int i=1;i<=n;i++)mi2[i]=mi2[i-1]*2%modp;
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			mp[x].push_back(y);mp[y].push_back(x);
		}
		for(int i=1;i<=n;i++)dfs(i,i,i);
		if(K>0){
			ans=n;
			for(int i=1;i<=n;i++)for(int j=1;j<i;j++)ans+=(dist[i][j]==abs(a[i]-a[j])+K);
			cout<<ans<<'\n';
		}
		if(K==0){
			for(int i=1;i<=n;i++)dfsEX(i,i,i);
			cout<<ans<<'\n';
		}
		if(K<0){
			if(K<-n)cout<<n<<'\n';
			else{
				
			}
		}
		for(int i=1;i<=n;i++)mp[i].clear();
	}
	return 0;
}

ce
