#include<bits/stdc++.h>
using namespace std;
#define sto ios::sync_with_stdio(0)
#define orz cin.tie(0);cout.tie(0)
#define endl "\n"
#define int long long
const int N=2e6+10;
int n,a[N],b1[N],b2[N];
vector<int> g[N];
void upd(int x,int v){
    if(v>=b1[x])b2[x]=b1[x],b1[x]=v;
    else if(v>b2[x]) b2[x]=v;
}
void dfs(int x,int fa){
    for(auto y:g[x]){
        if(y==fa) continue;
        dfs(y,x);
        int d1=max(0ll,a[y])-max(0ll,a[x]);
        int d2=max(0ll,-a[y])-max(0ll,-a[x]);
        if(d1<d2) swap(d1,d2);
        upd(x,b1[y]+d1);upd(x,b2[y]+d2);
    }
}
signed main(){
    sto;orz;int T;cin>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            b1[i]=b2[i]=0;
            g[i].clear();
        }
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs(1,0);
        cout<<abs(a[1])+b1[1]+b2[1]<<endl;
    }
    return 0;
}