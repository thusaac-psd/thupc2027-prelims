#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N=2e6+5;
vector<int> g[N];
int a[N],add[N],del[N],ans;
void dfs(int x,int pa){
    int M=-1,m=-1,U=-1,u=-1;
    if(a[x]>=0) del[x]=a[x];
    else add[x]=-a[x];
    for(auto c:g[x]){
        if(c==pa) continue;
        dfs(c,x);
        if(add[c]>=M){
            m=M;
            M=add[c];
        }else if(add[c]>=m) m=add[c];
        if(del[c]>=U){
            u=U;
            U=del[c];
        }else if(del[c]>=u) u=del[c];
    }
    add[x]=max(add[x],m);
    del[x]=max(del[x],u);
    del[x]=max(del[x],add[x]+a[x]);
    add[x]=max(add[x],del[x]-a[x]);
}
void dfs2(int x,int pa){
    ans+=max(0LL,add[x]-add[pa]);
    ans+=max(0LL,del[x]-del[pa]);
}

void solve(){
    int n;
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<n;i++){
        int l,r;
        cin>>l>>r;
        g[l].push_back(r);
        g[r].push_back(l);
    }
    dfs(1,1);
    dfs2(1,1);
    cout<<ans<<endl;
}

signed main(){
    int t;
    cin>>t;
    while(t--)
    solve();
}
