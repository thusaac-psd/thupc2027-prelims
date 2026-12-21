#include <iostream>
#include <vector>
#define int long long
using namespace std;
const int N=2e6+5;
int n,ans1,ans2;
int a[N],a1[N],a2[N],add[N],sub[N];
vector<int> g[N];
void dfs(int u,int f){
    for(int v:g[u]){
        if(v==f) continue;
        dfs(v,u);
        int x=a[u],y=a[v];
        int addx=max(0LL,x),addy=max(0LL,y);
        int subx=max(0LL,-x),suby=max(0LL,-y);
        int add=addx-addy,sub=subx-suby;
        int tmp1=max(0LL,a1[v]-min(add,sub));
        int tmp2=max(0LL,a2[v]-max(add,sub));
        if(tmp1>a1[u]) a2[u]=a1[u],a1[u]=tmp1;
        else if(tmp1>a2[u]) a2[u]=tmp1;
        if(tmp2>a1[u]) a2[u]=a1[u],a1[u]=tmp2;
        else if(tmp2>a2[u]) a2[u]=tmp2;
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        g[i].clear();
        scanf("%lld",&a[i]);
        a1[i]=a2[i]=0;
    }
    for(int i=1,u,v;i<n;i++){
        scanf("%lld%lld",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    printf("%lld\n",a1[1]+a2[1]+abs(a[1]));
}
signed main(){
    int T; cin>>T;
    while(T--) solve();
    return 0;
}
