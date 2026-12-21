#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000010
int a[N],ans=0;
vector <int> vc[N];
void dfs(int id,int f){
	vector <int> va,vb;
	va.push_back(0); va.push_back(0);
	vb.push_back(0); vb.push_back(0);
	if (a[id]>=0) va.push_back(a[id]);
	else vb.push_back(-a[id]);
	for (auto x:vc[id]){
		if (x==f) continue;
		if (a[x]>=0) va.push_back(a[x]);
		else vb.push_back(-a[x]);
		dfs(x,id);
	}
	sort(va.begin(),va.end());
	sort(vb.begin(),vb.end());
	ans-=va[va.size()-2]+vb[vb.size()-2];
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0); 
	int t; cin>>t;
	while (t--){
		int n; cin>>n; ans=0;
		for (int i=1; i<=n; i++) cin>>a[i],ans+=abs(a[i]);
		for (int i=1; i<=n; i++) vc[i].clear();
		for (int i=1; i<n; i++){
			int u,v; cin>>u>>v;
			vc[u].push_back(v);
			vc[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
}