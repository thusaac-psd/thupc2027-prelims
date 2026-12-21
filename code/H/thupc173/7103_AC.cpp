#include <bits/stdc++.h>
using namespace std;
int a[2000006];
vector<int>g[2000006];
long long Pos,Neg,ans;
long long POS[2000006],NEG[2000005];
void dfs1(int u,int f){
    POS[u]=NEG[u]=0;
    for(int v:g[u]){
        if(v==f)continue;
        dfs1(v,u);
        POS[u]=max(POS[u],POS[v]+max(0,a[v]-a[u]));
        NEG[u]=max(NEG[u],NEG[v]+max(0,a[u]-a[v]));
    }
}
void dfs(int u,int f,long long pos,long long neg){
    ans=max(ans,max(pos,POS[u])+max(0,a[u]));
    ans=max(ans,max(neg,NEG[u])+max(0,-a[u]));
    long long mx=pos,sec=0;
    long long MX=neg,SEC=0;
    for(int v:g[u]){
        if(v==f)continue;
        if(mx<POS[v]+max(0,a[v]-a[u])){
            sec=mx;
            mx=POS[v]+max(0,a[v]-a[u]);
        }else{
            sec=max(sec,POS[v]+max(0,a[v]-a[u]));
        }
        if(MX<NEG[v]+max(0,a[u]-a[v])){
            SEC=MX;
            MX=NEG[v]+max(0,a[u]-a[v]);
        }else{
            SEC=max(SEC,NEG[v]+max(0,a[u]-a[v]));
        }
    }
    for(int v:g[u]){
        if(v==f)continue;
        dfs(v,u,(POS[v]+max(0,a[v]-a[u])==mx?sec:mx)+max(0,a[u]-a[v]),(NEG[v]+max(0,a[u]-a[v])==MX?SEC:MX)+max(0,a[v]-a[u]));
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            g[i].clear();
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        ans=0;
        dfs1(1,0);
        dfs(1,0,0,0);
        cout<<ans<<'\n';
    }
}