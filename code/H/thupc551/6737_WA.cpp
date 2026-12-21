#include<bits/stdc++.h>
using namespace std;
const int N = 2e6 + 5;
int cov[N];
vector<int> E[N];
int a[N];
typedef long long ll ;
int n ;
ll pos[N] , neg[N];
ll d[N] , mat[N];
ll res = 0;
void dfs(int fa,int u) {
    pos[u] = neg[u] = 0;
    d[u] = a[u] - a[fa];
    ll mx = 0;

    ll mxp = 0 , mxn = 0;
    for(auto v : E[u]) {
        if(v == fa) continue ;
        dfs(u , v) ;
        mxp = max(mxp , pos[v]) ;
        mxn = max(mxn , neg[v]) ;
    }
    if(d[u] > 0) {
        mat[u] = min(d[u] , mxn);
        res += min(d[u] , mxn) ;
        mxp += max(0LL , d[u] - mxn);
        mxn = max(0LL , mxn - d[u]) ;
        d[u] -= mat[u];
    }
    else {
        mat[u] = -min(-d[u] , mxp) ;
        res += min(-d[u] , mxp) ;
        mxn += max(0LL , -d[u] - mxp) ;
        mxp = max(0LL , mxp - (-d[u])) ;
        d[u] += -mat[u] ;
    }
    pos[u] = mxp;
    neg[u] = mxn;

    // printf("u %d %lld %lld , %lld %lld\n" , u , pos[u] , neg[u] , d[u] , mat[u]) ;
}

void dfs2(int fa,int u,ll p,ll n) {
    ll mxp = 0 , mxn = 0;
    for(auto v : E[u]) {
        if(v == fa) continue ;
        mxp = max(mxp , pos[v]) ;
        mxn = max(mxn , neg[v]) ;
    }
    if(mat[u] > 0) mxn -= mat[u] ; ///传下去正数，和负数配
    else mxp += mat[u];
    mxp = max(0LL , mxp) ;
    mxn = max(0LL , mxn) ;

    // printf("on %d , %lld %lld , %lld %lld\n" , u , mxp , mxn , p , n) ;

    if(p > mxn && d[u] < 0) {
        ll z= min(p - mxn , -d[u]) ;
        d[u] += z;
        p -= z;
    }
    if(n > mxp && d[u] > 0) {
        ll z = min(n - mxp , d[u]);
        d[u] -= z;
        n -= z;
    }
    if(mat[u] > 0) p += mat[u];
    else n -= mat[u];


    for(auto v : E[u]) {
        if(v == fa) continue ;
        dfs2(u , v , p , n) ;
    }
}
ll f[N] , g[N];
int hasp[N] , hasn[N];
void dfs3(int fa,int u) {
    int fcnt = 0 , gcnt = 0;
    ll sf = 0 , sg = 0;
    for(auto v : E[u]) {
        if(v == fa) continue ;
        dfs3(u , v) ;
        if(hasp[v]) fcnt++ , sf += f[v];
        if(hasn[v]) gcnt++ , sg += g[v];
    }
    f[u] = g[u] = 0;
    hasp[u] = fcnt ;
    hasn[u] = gcnt;
    if(fcnt <= 1) f[u] = sf ;
    if(gcnt <= 1) g[u] = sg;
    if(d[u] > 0) {
        hasp[u] = 1;f[u] += d[u];
    }
    if(d[u] < 0) {
        hasn[u] = 1 ;g[u] -= d[u];
    }
    return ;
}
void solv() {
    cin >> n;
    for(int i =1;i <= n;i++) {
        cin >> a[i];
        E[i].clear() ;
    }
    for(int i= 1;i < n;i++) {
        int u , v;cin >> u >> v;
        E[u].push_back(v) ;
        E[v].push_back(u) ;
    }
    res = 0;
    dfs(0 , 1) ;

    dfs2(0 , 1 , 0 , 0) ;
    // for(int i = 1;i <= n;i++) printf("%d %lld\n" , i, d[i]) ;
    // printf("cur res %lld\n" , res );
    dfs3(0 , 1) ;

    // res += (pos[1] + neg[1]) ;
    // printf("F %lld %lld , %lld %lld\n" , f[1] , g[1] , pos[1] , neg[1]) ;

    res += f[1] + g[1];
    pos[1] -= f[1];
    neg[1] -= g[1];
    res += 2*max(pos[1] , neg[1]) ;

    cout << res << '\n' ;
}
int main() {
    ios::sync_with_stdio(false) ; cin.tie(0) ;
    int t; cin >> t;
    while(t--) solv() ;
}