#pragma GCC optimize("O2,O3")
#pragma GCC target("avx2,sse3")
#include<bits/stdc++.h>
using namespace std;
bool St;
int n;
string s[150010];
const int MOD1 = 998244353,MOD2 = 1e9 + 7,base = 1e8 + 7;
int st[150010],tot = 0;
typedef pair<int,int> pii;
typedef long long ll;
ll FF(int x,int y){
    return 1LL * x * (MOD2 + 1) + y;
}
const int P = 50000000;
int nE;
int key[P+3000];ll val[P+3000];
int buf[15000010],tmp[30000010],pre[15000010],L[150010],res[15000010],rev[15000010];
int getpos(ll x){
    int p=x%P;
    while(val[p]&&val[p]!=x)p++;
    if(!val[p])val[p]=x,key[p]=++nE;
    return key[p];
}
int lst = -1;
bool vis[150010];
int LIM,ALL = 0;
void dfs(int u){
    vis[u] = 1;
    ALL++;
    for(int j = 0; j < L[u] - LIM + 1; j++){
        int id = st[u] + j;
        int oo = res[id];
        while(tmp[oo]){
            int v = rev[tmp[oo]];
            if(!vis[v]) dfs(v);
            tmp[oo] = pre[tmp[oo]];
        }
    }
    lst = u;
}
void dfss(int u){
//    cout<<"!! "<<u<<'\n';
    vis[u] = 1;
    ALL++;
    for(int j = LIM - 1; j < L[u]; j++){
        int id = st[u] + j;
        int oo = buf[id];
        while(tmp[oo]){
            int v = rev[tmp[oo]];
//            cout<<"?? "<<u<<" "<<v<<'\n';
            if(!vis[v]) dfss(v);
            tmp[oo] = pre[tmp[oo]];
        }
    }
}
bool check(int lim){
    memset(tmp,0,sizeof(tmp));
    for(int i = 1; i <= tot; i++) pre[i] = tmp[buf[i]],tmp[buf[i]] = i;
    LIM = lim;
    memset(vis,0,sizeof(vis));
    lst = -1;
    ALL = 0;
    dfs(1);
    if(ALL != n) return 0;
    memset(tmp,0,sizeof(tmp));
    for(int i = 1; i <= tot; i++) pre[i] = tmp[res[i]],tmp[res[i]] = i;
    memset(vis,0,sizeof(vis));
    ALL = 0;
    dfss(lst);
    return ALL == n;
}
bool Ed;
const int INF = 1e9 + 7;
signed main(){
//    freopen("1.in","r",stdin);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int mn = INF;
    tmp[0] = pre[0] = 1;
    for(int i = 1; i <= 15000000; i++) tmp[i] = 1LL * tmp[i - 1] * base % MOD1,pre[i] = 1LL * pre[i - 1] * base % MOD2;
    for(int i = 1; i <= n; i++){
        cin>>s[i];
        int len = (int)s[i].size();
        L[i] = len;
        mn = min(mn,len);
        st[i] = tot + 1;
        ll tmp1 = 0,tmp2 = 0;
        for(int j = 0; j < len; j++){
            int id = st[i] + j;
            tmp1 = (tmp1 * base + s[i][j]) % MOD1;
            tmp2 = (tmp2 * base + s[i][j]) % MOD2;
            buf[id] = getpos(FF(tmp1,tmp2));
            rev[id] = i;
        }
        tmp1 = 0,tmp2 = 0;
        for(int j = len - 1; j >= 0; j--){
            int id = st[i] + j;
            (tmp1 += 1LL * s[i][j] * tmp[len - 1 - j]) %= MOD1;
            (tmp2 += 1LL * s[i][j] * pre[len - 1 - j]) %= MOD2;
            res[id] = getpos(FF(tmp1,tmp2));
        }
        tot += len;
    }
    int l = 1,r = mn,ans = 0;
    while(l <= r){
        int mid = (l + r) >> 1;
        if(check(mid)) ans = mid,l = mid + 1;
        else r = mid - 1;
    }
    cout<<ans<<'\n';
    cerr<<1.0 * (&St - &Ed) / 1048576.0<<'\n';
    return 0;
}