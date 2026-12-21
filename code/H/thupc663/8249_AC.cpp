#include<bits/stdc++.h>
#define int long long
#define N 5000005
using namespace std;
int a[N];
vector<int>ve[N];
int f1[N],f2[N];
int dp1[N],dp2[N];
void dfsiz(int x,int fa){
	bool flg=0;
	for(int i:ve[x])
	if(i!=fa)flg=1,dfsiz(i,x),f1[x]=max(f1[x],f1[i]+max(0ll,a[i])),f2[x]=min(f2[x],f2[i]+min(0ll,a[i]));
	if(!flg)
	f1[x]=max(0ll,-a[x]),
	f2[x]=min(0ll,-a[x]);
	a[x]-=a[fa];
//	cout<<f1[x]<<' '<<f2[x]<<' '<<x<<'\n';
}
int ans;
void dfs(int x,int fa){
	dp1[x]=dp1[fa];
	if(f1[x]+dp1[x]<0)a[x]=max(min(0ll,a[x]),a[x]+dp1[x]+f1[x]),dp1[x]=-f1[x];
	dp2[x]=dp2[fa];
	if(f2[x]+dp2[x]>0)a[x]=min(max(0ll,a[x]),a[x]+dp2[x]+f2[x]),dp2[x]=-f2[x];
	ans+=abs(a[x]);
	if(a[x]<0)dp1[x]+=a[x];
	if(a[x]>0)dp2[x]+=a[x];
//	cout<<a[x]<<' '<<x<<'\n';
	int mx1=-1,mx2=-1,id=-1;
	for(int i:ve[x])
	if(i!=fa){
		int flc=f1[i]+max(0ll,a[i])+dp1[x];
		if(flc>mx1)mx2=mx1,id=i,mx1=flc;
		else if(flc>mx2)mx2=flc;
	}
	if(id==-1)return;
	if(mx2==-1){
		dfs(id,x);
		return;
	}
	ans+=mx2*2;
	dp1[x]-=mx2;
	dp2[x]+=mx2;
	dfs(id,x);
}
void solve(){
	ans=0;
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)
	cin>>a[i],ve[i].clear(),f1[i]=f2[i]=dp1[i]=dp2[i]=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		ve[u].push_back(v);
		ve[v].push_back(u);
	}
	dfsiz(1,0);
	dfs(1,0);
	cout<<ans<<'\n';
}
signed main(){
	//	freopen(".in","r",stdin);
	//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t=1;
	cin>>t;
	while(t--)solve();
	return 0;
}
/*
1
4
0 1 1 1
1 2
1 3
1 4

1
3
2 -1 2
1 2
2 3

2 -3 3 -2

*/