#include<bits/stdc++.h>
#define int long long
using ll=long long;
using namespace std;
const int N=2e3+5,p=1e9+7;
int n,k,a[N],dis[N][N],in[N],nxt[N];
ll pw2[N],ans;
vector<int>g[N];
inline void bfs(int s){
	for(int i=1;i<=n;++i)dis[s][i]=-1;
	queue<int>q;q.push(s);dis[s][s]=0;
	while(q.size()){
		int now=q.front();q.pop();
		for(int nx:g[now]){
			if(dis[s][nx]==-1){dis[s][nx]=dis[s][now]+1;q.push(nx);}
		}
	}
	return;
}
inline void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;++i)g[i].clear();
	for(int i=1,u,v;i<n;++i){cin>>u>>v;g[u].push_back(v);g[v].push_back(u);}
	for(int i=1;i<=n;++i)cin>>a[i];
	for(int i=1;i<=n;++i)bfs(i);
	ans=n;
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j){
			if(abs(a[i]-a[j])==dis[i][j]+k)(ans+=1)%=p;
		}
	}
	fill(in+1,in+1+n,0);fill(nxt+1,nxt+1+n,0);
	if(k<=0&&k%2==0){
		if(k==0){
			for(int u=1;u<=n;++u){
				for(int v:g[u]){
					if(v>u){
						if(a[v]-a[u]==1){nxt[u]=v;}
						else if(a[u]-a[v]==1){nxt[v]=u;}
					}
				}
			}
			for(int u=1;u<=n;++u)if(nxt[u]!=0)in[nxt[u]]++;
			for(int u=1;u<=n;++u){
				if(!in[u]){
					int len=0,cur=u;
					while(cur){len++;cur=nxt[cur];}
					// cout<<len<<"\n\n";
					if(len>=3)(ans+=(pw2[len]-1-len-1LL*len*(len-1)/2+p)%p)%=p;
				}
			}
		}else{
			for(int u=1;u<=n;++u){//枚举u为中心点
				queue<int>q;vector<int>u_dis(n+1,-1),bra(n+1,-1);//某点所属分支和到中心点的距离
				q.push(u);u_dis[u]=0;
				for(int nx:g[u]){bra[nx]=nx;q.push(nx);u_dis[nx]=1;}
				while(q.size()){
					int now=q.front();q.pop();
					for(int nx:g[now]){
						if(u_dis[nx]==-1){u_dis[nx]=u_dis[now]+1;bra[nx]=bra[now];q.push(nx);}
					}
				}
				map<int,vector<pair<int,int>>>mp;//{距离,分支}
				for(int u=1;u<=n;++u){
					int val=a[u]-u_dis[u];
					mp[val].push_back({u_dis[u],bra[u]});
				}
				for(auto&pai:mp){
					auto&v=pai.second;
					sort(v.begin(),v.end());
					map<int,int>pre;int tot=0,x=0;
					while(x<v.size()){
						int di=v[x].first;
						vector<int>lis;
						while(x<v.size()&&v[x].first==di){lis.push_back(v[x].second);++x;};
						int sz=lis.size();
						if(sz>=3)(ans+=(pw2[sz]-1-sz-1LL*sz*(sz-1)/2+p)%p)%p;
						for(int br:lis){
							int av=tot-pre[br];
							if(av>=2)(ans+=(pw2[av]-1-av+p)%p)%=p;
						}
						for(int br:lis){pre[br]++;tot++;}
					}
				}
			}
		}
	}
	cout<<ans%p<<"\n";return;
}
signed main(void){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	pw2[0]=1;for(int i=1;i<N;++i)pw2[i]=(pw2[i-1]*2)%p;
	int _;cin>>_;
	while(_--)solve();
	return 0;
}