#include<bits/stdc++.h>
using namespace std;
int n , m;
typedef pair<int,int> pii ;
typedef long long ll;
const ll mod = (1LL << 61) - 1;
const ll bs = 3737;
const int N = 1.5e5 + 5;
string s[N];
vector<ll> pre[N] , suf[N];

vector<int> E[N * 2];
int id[N * 2];
int dft , low[N * 2] , dfn[N * 2] , in[N * 2] , st[N * 2] , top , cnt;
void dfs(int u) {
    dfn[u] = low[u] = ++dft;
    st[++top] = u; in[u] = 1;
    for(auto v : E[u]) {
        if(!dfn[v]) {
            dfs(v) ;
            low[u] = min(low[u] , low[v]);
        }
        else if(in[v]) {
            low[u] = min(low[u] , dfn[v]);
        }
    }
    if(low[u] == dfn[u]) {
        ++cnt;
        do{
            int v = st[top];
            id[v] = cnt;
            in[v] = 0;
        }while(st[top--] != u);
    }
}
bool chk(int l) {
    vector<ll> v;
    for(int i = 1;i <= n;i++) {
        v.push_back(pre[i][l]);
        v.push_back(suf[i][s[i].size() - l + 1]) ;
    }
    sort(v.begin() , v.end()) ;
    v.erase(unique(v.begin() , v.end()) , v.end()) ;

    auto get = [&](ll x) -> int {
        return lower_bound(v.begin() , v.end() , x) - v.begin() ;
    };
    for(int i = 0;i < v.size() ; i++) {
        E[i].clear() ;
        dfn[i] = 0;
    }
    dft = cnt = 0;

    for(int i = 1;i <= n;i++) {
        ll a = pre[i][l] , b = suf[i][s[i].size() - l + 1] ;
        if(a != b){
            int u = get(a) , v = get(b);
            // printf("adde %d %d\n" , u , v) ;
            E[u].push_back(v) ;
        }
    }

    dfs(0) ;

    for(int i = 0 ; i < v.size() ; i++) {
        if(id[i] != id[0]) return 0;
    }
    return 1;
}
int main() {
    ios::sync_with_stdio(false) ; cin.tie(0) ;
    cin >> n;
    for(int i = 1;i <= n;i++)     cin >> s[i];
    int d = 1e9;
    for(int i = 1;i <= n;i++) {
        d = min(d , (int)s[i].size()) ;
        pre[i].resize((int)s[i].size() + 1) ;
        suf[i].resize((int)s[i].size() + 1);
        for(int j = 1;j <= s[i].size() ; j++) {
            pre[i][j] = ((__int128)pre[i][j - 1] * bs + s[i][j - 1]) % mod;
        }
        suf[i][s[i].size()] = s[i].back() ;
        ll pw = 1;
        for(int j = s[i].size() - 1;j >= 1;j--) {
            pw = (__int128)pw * bs % mod ;
            suf[i][j] = (suf[i][j + 1] + (__int128)pw * s[i][j - 1]) % mod ;
        }
    }

    // chk(2) ; return 0;
    for(int i = d ; i >= 1 ; i--) {
        if(chk(i)) {
            cout << i << '\n' ; return 0;
        }
    }
    cout << 0 << '\n' ;
    return 0;
}