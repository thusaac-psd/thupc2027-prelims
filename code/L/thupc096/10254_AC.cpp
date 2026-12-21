#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define endl '\n'
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
const int mod=1000000007;
int res;
int cas,n,k,a[2009],dis[2009][2009],tp[2009],pw2[2009],inv[2009],sid[2009];
int b[2009],m,ca[2009],dc[2009][2009];
int upk[2009];
vector<int> g[2009];
vector<int> ads[2009];
int qpow(int a,int b,int res=1){
	while(b){if(b&1)res=res*a%mod;a=a*a%mod;b>>=1;}
	return res;
}
void dfs(int u,int f,int d,int p){
	dis[u][p]=dis[p][u]=d;
	for(int v:g[u])if(v!=f)dfs(v,u,d+1,p);
}
void dfs2(int u,int f){
	tp[u]+=tp[f];
	for(int v:g[u])if(v!=f)dfs2(v,u);
}
int stk[2009],ttop;
void rd1(int u,int f,int p){
	stk[++ttop]=u;
	if(ttop>k/2)upk[u]=stk[ttop-k/2+1];
	else upk[u]=0;
	if(upk[u]&&dc[ca[u]][dis[u][p]-k/2])
		ads[upk[u]].push_back(dc[ca[u]][dis[u][p]-k/2]);
	for(int i=0;i<(int)g[u].size();i++)if(g[u][i]!=f)sid[g[u][i]]=i;
	for(int v:g[u])if(v!=f)rd1(v,u,p);
	ttop--;
}
int cur[2009],ctmp[2009],c2[2009][2009],tmp[2009][2009],tot[2009],vis[2009],top;
void dfs3(int u,int f,int p){
	for(int v:g[u])if(v!=f){
		for(int x:ads[v]){
			(ctmp[x]*=inv[c2[v][x]+1])%=mod;
			c2[v][x]++;
			(ctmp[x]*=c2[v][x]+1)%=mod;
		}
	}
	top++;
	for(int v:g[u])if(v!=f){
		for(int x:ads[v]){
			if(vis[x]!=top){
				if(u!=p)(res+=cur[x]*(ctmp[x]-1))%=mod;
				else (res+=ctmp[x]-1)%=mod;
			}
			vis[x]=top;
		}
	}
	if(u==p){
		for(int v:g[u])if(v!=f)
			for(int x:ads[v])res--;
	}
	for(int v:g[u])if(v!=f){
		for(int x:ads[v]){
			c2[v][x]--;
			ctmp[x]=1;
		}
	}
	// if(u==2&&p==2){
		// for(int i=1;i<=m;i++)cout<<c2[i]<<' ';cout<<endl;
	// }
	if(u==p)for(int i=1;i<=n;i++)cur[i]=0;
	for(int v:g[u])if(v!=f){
		for(int x:ads[v]){
			if(u==p)cur[x]=((cur[x]+1)*inv[1+tmp[v][x]]+mod-1)%mod;
			else cur[x]=(cur[x]*inv[1+tmp[v][x]])%mod;
			tmp[v][x]++;
			if(u==p)cur[x]=((cur[x]+1)*(1+tmp[v][x])+mod-1)%mod;
			else cur[x]=(cur[x]*(1+tmp[v][x]))%mod;
		}
	}
	for(int v:g[u])if(v!=f){
		for(int x:ads[v]){
			if(u==p)cur[x]=((cur[x]+1)*inv[1+tmp[v][x]]+mod-1)%mod;
			else cur[x]=(cur[x]*inv[1+tmp[v][x]])%mod;
			tmp[v][x]--;
			if(u==p)cur[x]=((cur[x]+1)*(1+tmp[v][x])+mod-1)%mod;
			else cur[x]=(cur[x]*(1+tmp[v][x]))%mod;
		}
		// if(p==2&&v==1){
			// cout<<b[2]<<endl;
		// }
		dfs3(v,u,p);
		for(int x:ads[v]){
			if(u==p)cur[x]=((cur[x]+1)*inv[1+tmp[v][x]]+mod-1)%mod;
			else cur[x]=(cur[x]*inv[1+tmp[v][x]])%mod;
			tmp[v][x]++;
			if(u==p)cur[x]=((cur[x]+1)*(1+tmp[v][x])+mod-1)%mod;
			else cur[x]=(cur[x]*(1+tmp[v][x]))%mod;
		}
	}
	for(int v:g[u])if(v!=f){
		for(int x:ads[v]){
			if(u==p)cur[x]=((cur[x]+1)*inv[1+tmp[v][x]]+mod-1)%mod;
			else cur[x]=(cur[x]*inv[1+tmp[v][x]])%mod;
			tmp[v][x]--;
			if(u==p)cur[x]=((cur[x]+1)*(1+tmp[v][x])+mod-1)%mod;
			else cur[x]=(cur[x]*(1+tmp[v][x]))%mod;
		}
	}
	if(u==p)for(int i=1;i<=n;i++)cur[i]=1;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	pw2[0]=1;for(int i=1;i<=2000;i++)pw2[i]=pw2[i-1]*2%mod;
	for(int i=1;i<=2005;i++)inv[i]=qpow(i,mod-2);
	cin>>cas;
	for(int tc=1;tc<=cas;tc++){
		cin>>n>>k;
		// if(tc==739)cout<<n<<' '<<k<<endl;
		for(int i=1;i<=n;i++)g[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
		// if(tc==739)cout<<u<<' '<<v<<endl;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i=1;i<=n;i++)dfs(i,0,0,i);
		for(int i=1;i<=n;i++)cin>>a[i];
		// if(tc==739)for(int i=1;i<=n;i++)cout<<a[i]<<' ';
		// continue;
		res=n;
		if(k>0){
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					if(dis[i][j]+k==abs(a[i]-a[j]))res++;
		}else if(!k){
			for(int i=1;i<=n;i++){
				for(int j=1;j<=n;j++)
					tp[j]=(i!=j&&dis[i][j]==a[i]-a[j]);
				dfs2(i,0);
				for(int j=1;j<=n;j++)if(tp[j])if(i!=j&&dis[i][j]==a[i]-a[j])
					(res+=pw2[tp[j]-1])%=mod;
			}
		}else{
			m=0;
			for(int i=1;i<=n;i++)b[++m]=a[i];
			sort(b+1,b+1+m);
			m=unique(b+1,b+1+m)-b-1;
			for(int i=1;i<=n;i++)
				ca[i]=lower_bound(b+1,b+1+m,a[i])-b;
			for(int i=1;i<=n;i++)
				for(int j=0,id=i;j<=n;j++){
					if(id>1&&b[id-1]==b[i]-j)id--;
					if(b[id]==b[i]-j)dc[i][j]=id;
					else dc[i][j]=0;
				}
			k=-k;
			if(k&1){
				for(int i=1;i<=n;i++)
					for(int j=i+1;j<=n;j++)
						if(dis[i][j]-k==abs(a[i]-a[j]))res++;
			}else{
				for(int i=1;i<=n;i++)cur[i]=ctmp[i]=1;
				for(int i=1;i<=n;i++){
					for(int j=1;j<=n;j++)ads[j].clear();
					rd1(i,0,i);
					dfs3(i,0,i);
					// cout<<i<<' '<<res<<endl;
				}
			}
		}
		// cout<<tc<<' ';
		cout<<res<<endl;
	}
	return 0;
}

