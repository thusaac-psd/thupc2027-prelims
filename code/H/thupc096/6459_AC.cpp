#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define endl '\n'
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
int cas,n,a[2000009],px[2000009],py[2000009],ap1[2000009],L[2000009],R[2000009],res;
vector<int> g[2000009];
void dfs(int u,int f){
	vector<int> dn={0,0};
	for(int v:g[u])if(v!=f){
		dfs(v,u);
		res-=min(px[u],px[v])+min(py[u],py[v]);
		int p=max(0ll,px[v]-px[u]),q=max(0ll,py[v]-py[u]);
		dn.push_back(L[v]=min(p,q));
		dn.push_back(R[v]=max(p,q)+ap1[v]);
	}
	sort(dn.begin(),dn.end());
	int ad=dn[(int)dn.size()-2];
	px[u]+=ad;py[u]+=ad;
	res+=px[u]+py[u];
	for(int v:g[u])if(v!=f){
		res-=min(L[v],ad);
		res-=min(R[v],ad);
	}
	ap1[u]=dn.back()-ad;
	// cout<<u<<' '<<px[u]<<' '<<py[u]<<' '<<ap1[u]<<' '<<res<<endl;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>cas;
	for(int tc=1;tc<=cas;tc++){
		cin>>n;res=0;
		for(int i=1;i<=n;i++)cin>>a[i],g[i].clear();
		// if(tc==43){
			// cout<<n<<endl;
			// for(int i=1;i<=n;i++)cout<<a[i]<<' ';cout<<endl;
		// }
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
			// if(tc==43){
				// cout<<u<<' '<<v<<endl;
			// }
		}
		// continue;
		for(int i=1;i<=n;i++){
			if(a[i]>=0)px[i]=a[i],py[i]=0;
			else px[i]=0,py[i]=-a[i];
		}
		dfs(1,0);
		// for(int i=1;i<=n;i++)cout<<px[i]<<' '<<py[i]<<endl;
		cout<<res<<endl;
	}
	return 0;
}

