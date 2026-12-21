#include<bits/stdc++.h>
#define int long long
#define N 2000005
using namespace std;
namespace shan{
	mt19937 rd(time(0));
	
	int T,n,a[N];
	vector<int>to[N];
	int f[N][2];
	void dfs(int x,int prt){
		f[x][0]=f[x][1]=0;
		for(auto it:to[x]){
			if(it==prt)continue;
			dfs(it,x);
			f[x][0]=max(f[x][0],f[it][0]);
			f[x][1]=max(f[x][1],f[it][1]);
		}
		int rl=a[x]-f[x][0]+f[x][1];
		if(rl>0)f[x][0]+=rl;else f[x][1]-=rl;
	}
	int ans=1e18;
	void dfs2(int x,int prt,int f0,int f1){
		ans=min(ans,max(f[x][0],f0)+max(f[x][1],f1));
		int m00=f0,m01=0;
		int m10=f1,m11=0;
		for(auto it:to[x]){
			if(it==prt)continue;
			
			if(f[it][0]>m00)m01=m00,m00=f[it][0];
			else if(f[it][0]>m01)m01=f[it][0];
			
			if(f[it][1]>m10)m11=m10,m10=f[it][1];
			else if(f[it][1]>m11)m11=f[it][1];
		}
		for(auto it:to[x]){
			if(it==prt)continue;
			int r0=f[it][0]==m00?m01:m00;
			int r1=f[it][1]==m10?m11:m10;
			int rl=a[x]-r0+r1;
			if(rl>0)r0+=rl;else r1-=rl;
			dfs2(it,x,r0,r1);
		}
	}
	signed main(){
		cin>>T;
		while(T--){
			cin>>n;ans=1e18;
			for(int i=1;i<=n;i++)
				cin>>a[i],to[i].clear();
			for(int i=1;i<n;i++){
				int x,y;cin>>x>>y;
				to[x].push_back(y);
				to[y].push_back(x);
			}
			dfs(1,0);
			dfs2(1,0,0,0);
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
3
2 -1 2
1 2
2 3
*/