#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,T;
int a[100009];
struct E{
    int v,nx;
}e[200009];
int h[100009],cnt;
int p[100009],o[100009];
int d[100009];
void add(int u,int v){
    e[++cnt]={v,h[u]};
    h[u]=cnt;
}
void solve(){
    cin>>n;
    for(int u=1;u<=n;++u){
        cin>>a[u];
    }
    cnt=0;
    for(int i=1;i<=n;++i){
        h[i]=-1;
    }
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        add(u,v);
        add(v,u);
    }
    for(int i=1;i<=n;++i){
        p[i]=0;
    }
    o[1]=1;
    int tot=1;
    for(int i=1;i<=tot;++i){
        int u=o[i];
        for(int id=h[u];id!=-1;id=e[id].nx){
            int v=e[id].v;
            if(v==p[u])continue;
            p[v]=u;
            o[++tot]=v;
        }
    }
    for(int i=1;i<=n;++i){
        d[i]=0;
    }
    int m=0;
    for(int i=n;i>=1;--i){
        int u=o[i];
        int f=abs(a[u]);
        int s=f;
        for(int id=h[u];id!=-1;id=e[id].nx){
            int v=e[id].v;
            if(v==p[u])continue;
            int l=d[v]+abs(a[u]-a[v]);
            if(l>=f){
                s=f;
                f=l;
            }else if(l>s){
                s=l;
            }
        }
        d[u]=f;
        if(f+s>m)m=f+s;
    }
    cout<<m/2<<'\n';
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}