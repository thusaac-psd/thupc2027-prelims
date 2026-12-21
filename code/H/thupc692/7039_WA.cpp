#include<bits/stdc++.h>
#define int long long
using namespace std;
int T;
void solve(){
	int n,u,v;
	cin>>n;
	vector<int> a(n+5),order,edge[n+5],fa(n+5,0);
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<n;i++){
		cin>>u>>v;
		edge[u].push_back(v);edge[v].push_back(u);
	}
	if(n==1){
		cout<<abs(a[1])<<endl;return ;
	}
	fa[1]=-1;
	queue<int> q;int ans=0;
	q.push(1);
	while(!q.empty()){
		int x=q.front();q.pop();
		order.push_back(x);
		for(auto i:edge[x]){
			if(i!=fa[x]){ fa[i]=x;q.push(i);}
		}
	}
	for(int i=n-1;i>=1;i--){
		int x=order[i];int p=fa[x];
		if((a[x]>=0 && a[p]>=0) || (a[x]<0 && a[p]<0))
			ans+=abs(a[p]-a[x]),a[p]=max(a[p],a[x]);//cout<<a[p]<<" ";
		else ans+=abs(a[x]);
	}
//	cout<<a[1]<<endl;
	ans+=abs(a[1]);
	cout<<ans<<endl;
}

signed main(){
//	freopen(".in","r",stdin);
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
} 