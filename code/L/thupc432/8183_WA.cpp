#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=1e9+7;
int T;
int p2[100005];
int n,k;
int a[10005];
struct node{
	int nex,to;
}e[1000005];
int tot;
int he[10005];
inline void add(int x,int y){
	e[++tot].nex=he[x];
	e[tot].to=y;
	he[x]=tot;
	return;
}

int dep[2005];
int f[2005][13];

int dp[2][2005];

inline void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	f[x][0]=fa;
	for (int i=1;i<=12;i++){
		f[x][i]=f[f[x][i-1]][i-1];
	}
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		dfs(v,x);
	}
	return;
}
inline int lca(int x,int y){
	if (dep[x]<=dep[y]){
		swap(x,y);
	}
	for (int i=12;i>=0;i--){
		if (dep[f[x][i]]>=dep[y]){
			x=f[x][i]; 
		}
	}
	if (x==y){
		return x;
	}
	for (int i=12;i>=0;i--){
		if (f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i]; 
		}
	} 
	return f[x][0];
}
inline int dis(int x,int y){
	int l=lca(x,y);
	return dep[x]+dep[y]-2*dep[l]; 
}
int ans;

inline void DFS(int x,int fa,int rt,int ct,int ds){
	int nt=ct;
	if (a[x]==a[rt]+ds){
		nt++;
		ans=(ans+p2[ct])%mod; 
	}
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		DFS(v,x,rt,nt,ds+1);
	}
	return;
}

int ca;
int cb;

inline void ddfs(int x,int fa,int dp,int lim){
	if (dp==lim){
		ca++;
	}
	else if (dp>lim){
		cb++;
	}
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		ddfs(v,x,dp+1,lim);
	}
	return;
}

inline void clear(){
	tot=0;
	ca=0;
	cb=0;
	
	for (int i=1;i<=n;i++){
		he[i]=0;
		dep[i]=0;
		for (int j=0;j<=12;j++){
			f[i][j]=0;
		}
		dp[1][i]=0;
		dp[0][i]=0;
	}
	
	
	return;
}

inline void solve(){ 
	clear(); 
	cin>>n>>k;
	for (int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		add(x,y);
		add(y,x);
	}
	for (int i=1;i<=n;i++){
		cin>>a[i];
	}
	dfs(1,0);
	if (k>0){
		int res=n;
		for (int x=1;x<=n;x++){
			for (int y=x+1;y<=n;y++){
				if (abs(a[x]-a[y])==dis(x,y)+k){
					res=(res+1)%mod; 
				}
			}
		}
		cout<<res<<'\n';
		return;
	}
	else if (k==0){
		ans=n;
		for (int x=1;x<=n;x++){
			for (int i=he[x];i;i=e[i].nex){
				int v=e[i].to;
				DFS(v,x,x,0,1);
			}
		}
		cout<<ans<<"\n";
	}
	else{
		ans=n;
		for (int x=1;x<=n;x++){
			for (int i=he[x];i;i=e[i].nex){
				int v=e[i].to;
				DFS(v,x,x,0,1);
			}
		}
		k*=-1;
		if (k%2==0){
			int d=k/2;
			if (d<=n){
				for (int x=1;x<=n;x++){
					vector<pair<int,int> >vec;
					 
					for (int i=he[x];i;i=e[i].nex){
						int v=e[i].to;
						ca=0;
						cb=0;
						ddfs(v,x,1,d);
						vec.push_back(make_pair(ca,cb));
					}
					
					int len=vec.size();
					
					for (int i=0;i<=len;i++){
						dp[0][i]=0;
						dp[1][i]=0;
					}
					int op=0;
					dp[0][0]=1;
					
					for (int i=0;i<len;i++){
						int A=vec[i].first;
						int B=vec[i].second;
						for (int j=len;j>=0;j--){
							int w=dp[1][j];
							if (j>=1){
								w=(w+A*dp[1][j-1]%mod)%mod;
							}
							w=(w+B*dp[0][j]%mod)%mod;
							dp[1][j]=w;
							if (j>=1){
								dp[0][j]=(dp[0][j]+A*dp[0][j-1]%mod)%mod;
							}
						}
					}
					
					int res=0;
					for (int i=3;i<=len;i++){
						res=(res+dp[0][i])%mod;
					}
					for (int i=2;i<=len;i++){
						res=(res+dp[1][i])%mod;
					}
					ans=(ans+res)%mod;
				}
			}
		}
		cout<<ans<<"\n";
	}
	return;
}



signed main(){
//	freopen("A.in","r",stdin); 
	p2[0]=1;
	for (int i=1;i<=6000;i++){
		p2[i]=p2[i-1]*2%mod;
	}
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}


