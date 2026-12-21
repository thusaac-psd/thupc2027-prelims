#include<bits/stdc++.h>
#define int long long
#define N 2000005
using namespace std;
namespace shan{
	int T,n,a[N];
	vector<int>to[N];int ans;
	int f[N][2];
	void dfs(int x,int prt){
		int m01=0,m02=0;
		int m11=0,m12=0;
		for(auto it:to[x]){
			if(it==prt)continue;
			dfs(it,x);
			
			if(f[it][0]>m01)m02=m01,m01=f[it][0];
			else if(f[it][0]>m02)m02=f[it][0];
			
			if(f[it][1]>m11)m12=m11,m11=f[it][1];
			else if(f[it][1]>m12)m12=f[it][1];
		}
		f[x][0]=m02;f[x][1]=m12;
		a[x]-=f[x][0];a[x]+=f[x][1];
		m01-=m02;m11-=m12;
		
		if(a[x]>0){int ex=min(a[x],m01);a[x]-=ex;m01-=ex;f[x][0]+=ex;}
		if(a[x]<0){int ex=min(-a[x],m11);a[x]+=ex;m11-=ex;f[x][1]+=ex;}
		
		int ex=min(m01,m11);
		f[x][0]+=ex;f[x][1]+=ex;
		m01-=ex;m11-=ex;
		
		if(a[x]>0){
			ans+=m11;
			f[x][0]+=a[x];
			ans+=max(0ll,m01-a[x]);
		}else{
			ans+=m01;
			f[x][1]+=-a[x];
			ans+=max(0ll,m11+a[x]);
		}
	}
	signed main(){
		cin>>T;
		while(T--){
			cin>>n;ans=0;
			for(int i=1;i<=n;i++)
				cin>>a[i],to[i].clear();
			for(int i=1;i<n;i++){
				int x,y;cin>>x>>y;
				to[x].push_back(y);
				to[y].push_back(x);
			}
			dfs(1,0);
			ans+=f[1][0]+f[1][1];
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