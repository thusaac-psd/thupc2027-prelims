#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int mod=1000000007;
int t,pw[5001],n,m,x,y,s,a[2001],fa[2001],nxt[2001],path[2001],dep[2001],val[2001],cnt;
vector<int>g[2001];
unordered_map<int,int>f;
inline void dfs1(int i,int k,int w,int p,int c){
	if(c!=1){
		s=(s+pw[c-2])%mod;
	}
	for(int j:g[i]){
		if(j!=k){
			if(a[j]-a[p]==w+1){
				dfs1(j,i,0,j,c+1);
			}
			else{
				dfs1(j,i,w+1,p,c);
			}
		}
	}
}
inline void dfs2(int i,int k,int w,int p){
	if(i!=p&&abs(a[i]-a[p])==w+m){
		s++;
	}
	for(int j:g[i]){
		if(j!=k){
			dfs2(j,i,w+1,p);
		}
	}
}
inline void dfs3(int i,int k,int w){
	if(w==m){
		f[a[i]]++;
		return;
	}
	for(int j:g[i]){
		if(j!=k){
			dfs3(j,i,w+1);
		}
	}
}
inline void dfs4(int i,int p){
	val[i]=0;
	cnt++;
	path[cnt]=i;
	if(i!=p&&(a[i]>a[p]||i>p)&&dep[i]-2*m==a[i]-a[p]&&cnt>m){
		nxt[i]=path[cnt-m];
	}
	else{
		nxt[i]=0;
	}
	for(int j:g[i]){
		if(j!=fa[i]){
			dep[j]=dep[i]+1;
			fa[j]=i;
			dfs4(j,p);
		}
	}
	cnt--;
}
inline void dfs5(int i){
	for(int j:g[i]){
		if(j!=fa[i]){
			val[j]+=val[i];
			dfs5(j);
		}
	}
}
signed main(){
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>t;
	pw[0]=1;
	for(int i=1;i<=5000;i++){
		pw[i]=pw[i-1]*2%mod;
	}
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			g[i].clear();
		}
		for(int i=2;i<=n;i++){
			cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		s=0;
		if(m==0){
			for(int i=1;i<=n;i++){
				dfs1(i,0,0,i,1);
			}
		}
		else if(m>0||m%2==1){
			for(int i=1;i<=n;i++){
				dfs2(i,0,0,i);
			}
			s/=2;
		}
		else{
			m=-m/2;
			for(int i=1;i<=n;i++){
				f.clear();
				dfs3(i,0,0);
				for(pair<int,int>i:f){
					if(i.second>=2){
						s=(s+pw[i.second]-i.second-1+mod)%mod;
					}
				}
			}
			for(int i=1;i<=n;i++){
				fa[i]=dep[i]=0;
				dfs4(i,i);
				for(int j=1;j<=n;j++){
					if(nxt[j]!=0){
						val[nxt[j]]++;
						val[j]--;
					}
				}
				dfs5(i);
				f.clear();
				for(int j=1;j<=n;j++){
					if(a[i]>a[j]&&dep[j]-2*m==a[i]-a[j]&&!f.count(a[j])){
						f[a[j]]=1;
						s=(s+pw[val[j]])%mod;
					}
				}
			}
		}
		s=(s+n)%mod;
		cout<<s<<'\n';
	}
	return 0;
}