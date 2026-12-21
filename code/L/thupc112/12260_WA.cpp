#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2005,mod=1e9+7,half=(mod+1)/2;
vector<int> g[N];
ll inv[N];
int n,k,a[N]; ll ans,ans2;
void clear(){
	ans=ans2=0;
	for(int i=1;i<=n;i++)
		g[i].clear();
}
void dfs(int u,int fa,int tar,ll ways){
	if(a[u]==tar&&fa){
		(ans+=ways)%=mod;
		ways*=2;
	}
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(v,u,tar+1,ways);
	}
}
void zero(){
	for(int i=1;i<=n;i++){
		(ans+=1)%=mod;
		dfs(i,0,a[i],1);
	}
}
void dfs2(int u,int fa,int dis,int src){
	if(u!=src){
		if(a[u]-a[src]==dis&&dis>0) ans++;//,printf("%d %d\n",u,src);
		else if(a[u]-a[src]==dis&&dis==0) ans2++;
	}
	for(int v:g[u]){
		if(v==fa) continue;
		dfs2(v,u,dis+1,src);
	}
}
void positive(){
	for(int i=1;i<=n;i++){
		ans++;
		dfs2(i,0,k,i);
	}
}
unordered_map<int,ll> pre,now[N],nxta[N],nxtb[N],spja[N],spjb[N],nnow,single,tmp;
void count2(int u,int fa,int dis,int tar){
	if(dis==tar){
		nnow[a[u]]++;
		single[a[u]]++;
		return;
	}
	for(int v:g[u]){
		if(v==fa) continue;
		count2(v,u,dis+1,tar);
	}
}
void count(int u,int fa,int dis,int tar,int src){
	if(dis==tar){
		now[src][a[u]]++;
		unordered_map<int,ll>().swap(tmp);
		unordered_map<int,ll>().swap(single);
		for(int v:g[u]){
			if(v==fa) continue;
			unordered_map<int,ll>().swap(nnow);
			count2(v,u,1,tar);
			for(auto [val,tot]:nnow){
				if(!tmp.count(val)) tmp[val]=1;
				(tmp[val]*=tot+1)%=mod;
			}
		}
		for(auto [val,tot]:tmp){
			(nxta[src][val+tar]+=tot+mod-1-single[val])%=mod;
			(nxtb[src][val-tar]+=tot+mod-1-single[val])%=mod;
			(spja[src][val+tar]+=tot+mod-1-single[val])%=mod;
			(spjb[src][val-tar]+=tot+mod-1-single[val])%=mod;
		}
		// return;
	}else if(dis>tar){
		nxta[src][a[u]+dis-tar]++;
		nxtb[src][a[u]-dis+tar]++;
	}
	for(int v:g[u]){
		if(v==fa) continue;
		count(v,u,dis+1,tar,src);
	}
}
ll f[2][2][2][4];
void negative(){
	positive();
	// printf("@ %d %lld\n",-k,ans+ans2/2);
	if((-k)%2==0){
		// printf("@ %d\n",-k);
		for(int i=1;i<=n;i++){
			int one=0;
			unordered_map<int,ll>().swap(pre);
			// unordered_map<int,ll>().swap(single);
			for(int v:g[i]){
				unordered_map<int,ll>().swap(now[v]);
				unordered_map<int,ll>().swap(nxta[v]);
				unordered_map<int,ll>().swap(nxtb[v]);
				unordered_map<int,ll>().swap(spja[v]);
				unordered_map<int,ll>().swap(spjb[v]);
				count(v,i,1,(-k)/2,v);
				for(auto [val,tot]:now[v]){
					if(!pre.count(val)) pre[val]=1;
					(pre[val]*=tot+1)%=mod;
					// single[val]+=tot;
					// one+=tot;
				}
			}
			for(auto [val,tot]:pre){
				memset(f,0,sizeof(f));
				f[0][0][0][0]=1;
				int nw=0,pre=1;
				for(int v:g[i]){
					swap(nw,pre);
					memcpy(f[nw],f[pre],sizeof(f[nw]));
					for(int x:{0,1})
						for(int y:{0,1})
							for(int z:{0,1,2,3}){
								(f[nw][x][y][min(z+1,3)]+=f[pre][x][y][z]*now[v][val])%=mod;
								if(!x) (f[nw][1][y][min(z+1,3)]+=f[pre][x][y][z]*nxta[v][val])%=mod;
								if(!y) (f[nw][x][1][min(z+1,3)]+=f[pre][x][y][z]*nxtb[v][val])%=mod;
							}
				}
				for(int x:{0,1})
					for(int y:{0,1})
						(ans+=f[nw][x][y][3])%=mod;
				// printf("@ %lld\n",f[nw][1][1][3]);
				memset(f,0,sizeof(f));
				f[0][0][0][0]=1;
				nw=0,pre=1;
				for(int v:g[i]){
					swap(nw,pre);
					memcpy(f[nw],f[pre],sizeof(f[nw]));
					for(int x:{0,1})
						for(int y:{0,1})
							for(int z:{0,1,2,3}){
								(f[nw][x][y][min(z+1,3)]+=f[pre][x][y][z]*now[v][val])%=mod;
								if(!x) (f[nw][1][y][min(z+1,3)]+=f[pre][x][y][z]*spja[v][val])%=mod;
								if(!y) (f[nw][x][1][min(z+1,3)]+=f[pre][x][y][z]*spjb[v][val])%=mod;
							}
				}
				(ans2+=mod-f[nw][0][1][3])%=mod;
				(ans2+=mod-f[nw][1][0][3])%=mod;
			}
		}
	}
}
void work(){
	clear();
	scanf("%d%d",&n,&k);
	for(int i=1;i<n;i++){
		int u,v; scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	if(k==0) zero();
	else if(k<0) negative();
	else if(k>0) positive();
	(ans+=ans2*half)%=mod;
	printf("%lld\n",ans);
}
int main(){
	inv[1]=1;
	for(int i=2;i<N;i++)
		inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	int t; scanf("%d",&t);
	while(t--) work();
	return 0;
}