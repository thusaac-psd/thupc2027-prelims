#include<bits/stdc++.h>
#define int long long
#define MOD 1000000007LL
//#define OI
#define lowbit(x) (x&(-x))
using namespace std;

int rt,ff,st[2010],cnt[2010],sz;
int w[2010];
vector<int> ed[2010];
int dfs(int ix,int dep,int pr){
	st[dep]=ix;
	int sm=1,ml=1;
	cnt[ix]=0;
	for(int i:ed[ix]){
		if(i==pr)continue;
		int sub=(dfs(i,dep+1,ix)+MOD-1)%MOD; //cnt calc after dfs bruh
		int z=cnt[i]+1;
		//676767676767676767
		sm=(sm*z+ml*sub)%MOD;
		ml=(ml*z)%MOD;
	}
	if(w[ix]-w[rt]!=ff+dep||w[ix]-w[rt]<0){
		return sm;
	}if(ix<=rt&&w[ix]-w[rt]==0){
		return sm;
	}if(ff>0||ff%2!=0){
		return (sm+1)%MOD;
	}if(ff==0){
		return (sm*2)%MOD;
	}
	cnt[st[dep-(-ff/2)+1]]++;
	return sm;
}
signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int T;cin>>T;
	while(T--){
		cin>>sz>>ff;
		for(int i=1;i<=sz;i++)ed[i].clear();
		for(int i=1;i<sz;i++){
			int u,v;cin>>u>>v;
			ed[u].push_back(v);
			ed[v].push_back(u);
		}for(int i=1;i<=sz;i++){
			cin>>w[i];
		}int res=0;
		for(rt=1;rt<=sz;rt++){
			res+=dfs(rt,0,0);
		}cout<<res%MOD<<'\n';
	}
	return 0;
}