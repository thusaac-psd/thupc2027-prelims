#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;
using ll=long long;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		vector<ll>a(n),hi(n),lo(n);
		for(int i=0;i<n;++i){
			cin>>a[i];
			hi[i]=lo[i]=max(0LL,a[i]);
		}
		vector<int>head(n,-1),to(2*n),nxt(2*n),par(n,-1),order{0};
		int m=0;
		auto add=[&](int u,int v){
			to[m]=v;nxt[m]=head[u];head[u]=m++;
		};
		for(int i=1,u,v;i<n;++i){
			cin>>u>>v;
			--u;--v;add(u,v);add(v,u);
		}
		for(size_t i=0;i<order.size();++i){
			int u=order[i];
			for(int e=head[u];e>=0;e=nxt[e])if(to[e]!=par[u]){
				par[to[e]]=u;order.push_back(to[e]);
			}
		}
		auto keep=[&](int u,ll x){
			if(x>hi[u]){lo[u]=hi[u];hi[u]=x;}
			else lo[u]=max(lo[u],x);
		};
		for(int i=n-1;i>=1;--i){
			int v=order[i],u=par[v];
			ll d=a[v]-a[u];
			keep(u,hi[v]-min(0LL,d));
			keep(u,lo[v]-max(0LL,d));
		}
		cout<<max(0LL,hi[0]-min(0LL,a[0]))
			+max(0LL,lo[0]-max(0LL,a[0]))<<'\n';
	}
}