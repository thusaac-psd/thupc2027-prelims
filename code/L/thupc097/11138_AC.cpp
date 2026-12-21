#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
const int N=2005,M=1e9+7;
vector<int>e[N];
int f[N],dep[N],a[N],tag[N],cnt[N];
int n,k,rt,h;
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;tag[dep[u]]=u;
    bool flag=(a[u]>a[rt]||(a[u]==a[rt]&&u>rt))&&(a[u]-a[rt]==(dep[u]+k));
    if(h<0){
        f[u]=flag;
        for(int i=0;i<e[u].size();i++){
            int v=e[u][i];
            if(v==fa)continue;
            dfs(v,u);
            f[u]+=f[v];
        }
        return;
    }
    if(h>0&&flag)cnt[tag[dep[u]-h+1]]++;
    int b=1;f[u]=1;
    for(int i=0;i<e[u].size();i++){
        int v=e[u][i];
        if(v==fa)continue;
		dfs(v,u);
        int w=cnt[v]+1,val=f[v]-1;
        if(f[v]<1)val+=M,val%=M;
        f[u]=(f[u]*w%M+b*val%M)%M;
        b=b*w%M;
    }
    if(h==0&&flag)f[u]=f[u]*2%M;
}
void solve(){
	//|a_u-a_v|=|dep_u-dep_v|
	//|a_u-a_v|=dep_u+dep_v-2dep_lca+k
	//max-min=dep_u+dep_v-2dep_lca+k
	//-2min=-2dep_lca+k
	//min=dep_lca-h 
    cin>>n>>k;
    for(int i=1;i<=n;i++)e[i].clear();
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        e[u].pb(v);e[v].pb(u);
    }
    for(int i=1;i<=n;i++)cin>>a[i];
    h=(k>0||k%2!=0)?-1:-k/2;
    dep[0]=-1;int ans=0;
    for(rt=1;rt<=n;rt++){
    	for(int i=1;i<=n;i++)cnt[i]=0;
        dfs(rt,0);ans=(ans+f[rt]+(h<0))%M;
    }cout<<ans<<"\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}