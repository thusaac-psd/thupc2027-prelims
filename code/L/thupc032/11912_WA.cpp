#include<bits/stdc++.h>
#define mod 1000000007
#define upd(x,y) x=(x+y)%mod
#define N 2005
using namespace std;
namespace shan{
	typedef long long ll;
	int T,n,k,a[N];
	vector<int>to[N];
	int sta[N],top,dep[N],halfk;
	int fk[N],fks[N],h[N],tot,p2[N];
	void dfs(int x,int prt){
		sta[++top]=x;
		if(halfk<top-1)fk[x]=sta[top-halfk],fks[x]=sta[top-halfk+1];
		else fk[x]=fks[x]=0;
		for(auto it:to[x]){
			if(it==prt)continue;
			dep[it]=dep[x]+1,dfs(it,x);
		}
		top--;
	}
	int vdw[N],vup[N];
	map<int,int>hup,hdw;
	vector<pair<int,int>>at[N],ls[3];
	vector<int>may;
	void solve(int x,int prt){
		for(auto [y,ex]:at[x]){
			hup[a[y]-(dep[y]-halfk)]+=ex;
			hdw[a[y]+(dep[y]-halfk)]+=ex;
		}
		if(dep[x]==halfk){
			may.push_back(a[x]);
			ls[0].push_back({a[x],1});
		}
		if(dep[x]>halfk){
			may.push_back(a[x]-(dep[x]-halfk));
			may.push_back(a[x]+(dep[x]-halfk));
			ls[1].push_back({a[x]-(dep[x]-halfk),p2[hup[a[x]-(dep[x]-halfk)]]});
			ls[2].push_back({a[x]+(dep[x]-halfk),p2[hdw[a[x]+(dep[x]-halfk)]]});
		}
		for(auto it:to[x])
			if(it!=prt)solve(it,x);
		for(auto [y,ex]:at[x]){
			hup[a[y]-(dep[y]-halfk)]-=ex;
			hdw[a[y]+(dep[y]-halfk)]-=ex;
		}
	}
	int solve(){
		halfk=-k/2;
		int ans=0;
		for(int i=1;i<=n;i++){
			dep[i]=0;
			dfs(i,0);
			for(int j=1;j<=n;j++)at[j].clear();
			hup.clear();hdw.clear();
			for(int j=1;j<=n;j++){
				if(!fk[j])continue;
				at[fk[j]].push_back({j,1});
				at[fks[j]].push_back({j,-1});
			}
			map<int,array<array<int,4>,4>>dp;
			for(auto it:to[i]){
				may.clear();
				ls[0].clear();ls[1].clear();ls[2].clear();
				solve(it,i);
				sort(ls[0].begin(),ls[0].end());
				sort(ls[1].begin(),ls[1].end());
				sort(ls[2].begin(),ls[2].end());
				sort(may.begin(),may.end());
				may.resize(unique(may.begin(),may.end())-may.begin());
				int p[3]={0,0,0};
				for(int j=0;j<(int)may.size();j++){
					int sum[3]={0,0,0},v=may[j];
					for(int o=0;o<3;o++)
						while(p[o]<(int)ls[o].size()&&ls[o][p[o]].first==v)
							upd(sum[o],ls[o][p[o]].second),p[o]++;
					if(!dp.count(v))dp[v][0][0]=1;
					auto &F=dp[v];
					for(int p=3;p>=0;p--){
						int np=min(3,p+1);
						for(int o=3;o>=0;o--){
							for(int me=0;me<1;me++)
								if(!(o>>me&1))upd(F[np][o|1<<me],(ll)F[p][o]*sum[me+1]);
							upd(F[np][o],(ll)F[p][o]*sum[0]);
						}
					}
				}
			}
			for(auto [v,F]:dp)
				upd(ans,(ll)F[3][0]+F[3][1]+(ll)F[3][2]+F[3][3]);
		}
		return ans;
	}
	signed main(){
		cin>>T;p2[0]=1;
		for(int i=1;i<=2000;i++)p2[i]=p2[i-1]*2%mod;
		while(T--){
			cin>>n>>k;
			for(int i=1;i<=n;i++)to[i].clear();
			for(int i=1;i<n;i++){
				int x,y;cin>>x>>y;
				to[x].push_back(y);
				to[y].push_back(x);
			}
			for(int i=1;i<=n;i++)cin>>a[i];
			if(k==0){
				int ans=n;
				for(int rt=1;rt<=n;rt++){
					auto dfs=[&](auto &&me,int x,int prt,int d,int v)->void{
						if(a[x]>a[rt]&&d==a[x]-a[rt])
							upd(ans,v),v=v*2%mod;
						for(auto it:to[x])
							if(it!=prt)me(me,it,x,d+1,v);
					};
					dfs(dfs,rt,0,0,1);
				}
				cout<<ans<<'\n';
				continue;
			}
			int ans=0;
			for(int i=1;i<=n;i++){
				auto dfs=[&](auto &&me,int x,int prt,int d)->void{
					if(i!=x&&d+k==abs(a[x]-a[i]))ans++;
					for(auto it:to[x])if(it!=prt)me(me,it,x,d+1);
				};
				dfs(dfs,i,0,0);
			}
			ans/=2;ans+=n;
			if(k>0||k%2||-k/2>=n){cout<<ans<<'\n';continue;}
			ans=(ans+solve())%mod;
			cout<<ans<<'\n';
		}
		return 0;
	}
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	shan::main();
	return 0;
}
/*
1
4 -2
1 2
2 3
2 4
0 1 0 0
*/