#include<bits/stdc++.h>
using namespace std;
#define ffor(i,j,k) for(int i=(j);i<=(k);i++)
#define rfor(i,j,k) for(int i=(k);i>=(j);i--)
#define ll long long
#define ull unsigned ll
#define pii pair<int,int>
#define pll pair<ll,ll>
#define umap unordered_map 
#define pq priority_queue
#define pb push_back
#define pf push_front
#define pob pop_back 
#define pof pop_front
#define vec vector 
#define sta stack 
#define que queue 
#define deq deque
#define fi first 
#define se second
#define fr front 
#define ba back
#define __ " "
#define gc getchar
#define file(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define endl '\n'
template<typename T>
void read(T &x){
    x=0;ll f=1;char c=gc();
    while(!isdigit(c)){
        if(c == '-'){
            f = -f;
        }
        c=gc();
    }while(isdigit(c)){
        x = x*10 + c - '0';
        c=gc();
    }
    x*=f;
}
template<typename T,typename ...A>
void read(T &x,A &...t){
    read(x);read(t...);
}
vec<int>G[2000005];
ll dp1[2000005],dp2[2000005];
void change(int x,ll val){
    //cout<<val<<endl;
    if(val >= dp1[x]){
        dp2[x] = dp1[x];
        dp1[x] = val;
    }else if(val >= dp2[x]){
        dp2[x] = val;
    }
}
void dfs(int u,int fa,const vec<int>&a){
    ll chk1 = max(0,-a[u]),chk2 = max(0,a[u]);
    for(auto v:G[u]){
        if(v != fa){
            dfs(v,u,a);
            ll chk3 = max(0,-a[v]),chk4 = max(0,a[v]);
            ll pl = max(chk3 - chk1,chk4 - chk2),mi = min(chk3 - chk1,chk4 - chk2);
            change(u,dp2[v]+mi);
            change(u,dp1[v]+pl);
        }
    }
}
void solve(){
    int n;
    cin>>n;
    vec<int>a(n+1,0);
    ffor(i,1,n){
        G[i].clear();
        dp1[i] = dp2[i] = 0;
        cin>>a[i];
    }
    ffor(i,1,n-1){
        int u,v;
        cin>>u>>v;
        G[u].pb(v);G[v].pb(u);
    }
    dfs(1,-1,a);
    cout<<abs(a[1]) + dp1[1]+dp2[1]<<endl;
}

int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}