#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+10;
int t,n,d,p,s,ans,a[N],b[N];
vector<int> g[N];
void dfs(int u,int fa){
    int x=0,y=0;
    for(int v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
        d=a[v]-a[u];
        if(d<0)d=-d;
        p=d+b[v];
        if(p>x){
            y=x;
            x=p;
        }else if(p>y)y=p;
    }
    s=abs(a[u]);
    b[u]=max(s,x);
    if(s*2>ans)ans=s*2;
    if(s+x>ans)ans=s+x;
    if(x+y>ans)ans=x+y;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--){
    	ans=0;
        cin>>n;
        for(int i=1;i<=n;i++){
        	cin>>a[i];
        	b[i]=0;
        	g[i].clear();
		}
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        cout<<ans/2<<'\n';
    }
    return 0;
}
