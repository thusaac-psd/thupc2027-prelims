#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
int T,n;
ll f[2000005][3][3],a[2000005],g[3][3];
vector<int>vec[2000005];
void dfs(int now,int fa){
	for(int x=0;x<3;x++){
		for(int y=x;y<3;y++){
			f[now][x][y]=-1e18;
		}
	}
	f[now][0][0]=-a[now];
	f[now][1][1]=0;
	f[now][2][2]=a[now];
	for(auto to:vec[now]){
		if(to==fa)continue;
		dfs(to,now);
		for(int x=0;x<3;x++){
			for(int y=x;y<3;y++){
				g[x][y]=-1e18;
			}
		}
		for(int x=0;x<3;x++){
			for(int y=x;y<3;y++){
				for(int z=0;z<3;z++){
					for(int w=z;w<3;w++){
						int mn=min(x+z-2,x-1),mx=max(y+w-2,y-1);
						if(-1<=mn&&mn<=1&&-1<=mx&&mx<=1)g[mn+1][mx+1]=max(g[mn+1][mx+1],f[now][x][y]+f[to][z][w]);
					}
				}
			}
		}
		for(int x=0;x<3;x++){
			for(int y=x;y<3;y++){
				f[now][x][y]=g[x][y];
			}
		}
	}
}
int main(){
	scanf("%d",&T);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
		for(int i=1;i<=n;i++)vec[i].clear();
		for(int i=1;i<n;i++){
			int u,v;scanf("%d%d",&u,&v);
			vec[u].push_back(v);
			vec[v].push_back(u);
		}
		dfs(1,0);
		ll ans=0;
		for(int x=0;x<3;x++){
			for(int y=x;y<3;y++)ans=max(ans,f[1][x][y]);
		}
		printf("%lld\n",ans);
	}
	return 0;
}