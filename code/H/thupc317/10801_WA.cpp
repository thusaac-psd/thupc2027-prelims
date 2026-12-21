#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e6+5;
ll n, m, a[N],f[N][2],ans;
vector<int>G[N];
inline void dp(int x,int fa){
	ll max1=0,max0=0,cnt=0,min1=1e16,min0=1e16;
	for(int i=0;i<G[x].size();i++){
		int v=G[x][i];
		if(v==fa)continue;
		dp(v,x),cnt++;
		max1=max(max1,f[v][1]);
		max0=max(max0,f[v][0]);
		min1=min(min1,f[v][1]);
		min0=min(min0,f[v][0]);
	}
	ll res=abs(a[x]+max1-max0);
	if(cnt==1){
		if(a[x]+max1-max0>0){
			ll cost=min(res,max1);
			ans+=cost;
			max1-=cost,res-=cost;
			if(res){
				max0+=res;
			}
		}else if(a[x]+max1-max0<0){
			ll cost=min(res,max0);
			ans+=cost;
			max0-=cost,res-=cost;
			if(res)max1+=res;
		}
	}else{
		if(a[x]+max1-max0>0){
			ll cost=min(res,max(0ll,max1-min1));
			ans+=cost;
			max1-=cost,res-=cost;
			if(res){
				max0+=res;
			}
		}else if(a[x]+max1-max0<0){
			ll cost=min(res,max(0ll,max0-min0));
			ans+=cost;
			max0-=cost,res-=cost;
			if(res)max1+=res;
		}
	}
	f[x][1]+=max1,f[x][0]+=max0;
	//cout << x << ' ' << ans << ' ' << f[x][1] << ' ' << f[x][0] << '\n';
}
int main(){
    int T;
    cin >>T;
    while(T--){
    	cin >> n;
    	ans=0;
    	for(int i=1;i<=n;i++)cin >> a[i];
    	for(int i=1;i<=n;i++)G[i].clear(),f[i][0]=f[i][1]=0;
    	for(int i=1;i<=n-1;i++){
    		int u,v;
    		cin >> u >> v;
    		G[u].push_back(v);
    		G[v].push_back(u);
    	}
    	dp(1,0);
    	//cout << f[1][0] << ' ' << ans << ' ' << f[1][1] << '\n';
    	cout << f[1][0]+ans+f[1][1] << '\n';
    }
    return 0;
}
