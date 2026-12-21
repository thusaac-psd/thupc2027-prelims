#pragma GCC optimize("Ofast")

#include<bits/stdc++.h>
using namespace std;
int n , m;
typedef pair<int,int> pii ;
typedef long long ll;
const ll mod = (1LL << 61) - 1;
const ll bs = 3737;
const int N = 1.5e5 + 5;
const int M = 1.5e7 + 5;
string s[N];
vector<ll> pre[N] , suf[N];

struct edge{
    int to , c , nx;
}Ed[M * 2] , Ed2[M * 2];
int head[N + M] , ecnt;
int head2[N + M];

void adde(int u,int v,int c) {
    // printf("adde %d %d %d\n" , u , v, c);
    ++ecnt ;
    Ed[ecnt].to = v;
    Ed[ecnt].c = c;
    Ed[ecnt].nx = head[u];
    head[u] = ecnt;

    Ed2[ecnt].to = u;
    Ed2[ecnt].c = c;
    Ed2[ecnt].nx = head2[v];
    head2[v] = ecnt;
}

int ncnt ;


vector<int> p;

void work(int l) {
    int pr = 0;
    for(int i = 0;i < p.size() ;i++) {
        if(s[p[i]].size() < l) break ;
        pr = i + 1;
    }
    // vector<ll> v; v.reserve(pr) ;
    // for(int i = 0;i < pr;i++) {
    //     v.push_back(pre[p[i]][l]) ;
    // }
    // sort(v.begin() , v.end()) ;
    // v.erase(unique(v.begin() , v.end()) , v.end()) ;

    // auto get = [&](ll x) -> int {
    //     int i = lower_bound(v.begin() , v.end() , x) - v.begin() ;
    //     if(i < v.size() && v[i] == x) return i;
    //     return -1;
    // };

    // vector<int> good(v.size()) , sid(pr) ;
    // for(int i = 0;i < pr;i++) {
    //     ll a = pre[p[i]][l];
    //     ll b = suf[p[i]][s[p[i]].size() - l + 1];
    //     int d = get(b) ;
    //     if(d != -1) good[d]++ ;
    //     sid[i] = d;
    // }
    // for(int i = 0;i < v.size() ; i++) {
    //     if(good[i]) good[i] = ++ncnt;
    // }
    // for(int i = 0;i < pr;i++) {
    //     ll a = pre[p[i]][l];
    //     int d = get(a) ;
    //     if(good[d]) adde(p[i] , good[d] , l) ;
    //     if(sid[i] != -1) adde(good[sid[i]] , p[i] , l) ;
    // }
    unordered_map<ll,int> mp ; mp.reserve(pr * 2) ;
    int cc = 0;
    for(int i = 0;i < pr;i++) {
        if(!mp.count(pre[p[i]][l])) {
            mp[pre[p[i]][l]] = cc++;
        }
    }
    auto get = [&](ll x) -> int {
        if(mp.count(x)) return mp[x];
        return -1;
    };

    vector<int> good(mp.size()) , sid(pr) ;
    for(int i = 0;i < pr;i++) {
        ll a = pre[p[i]][l];
        ll b = suf[p[i]][s[p[i]].size() - l + 1];
        int d = get(b) ;
        if(d != -1) good[d]++ ;
        sid[i] = d;
    }
    for(int i = 0;i < mp.size() ; i++) {
        if(good[i]) good[i] = ++ncnt;
    }
    for(int i = 0;i < pr;i++) {
        ll a = pre[p[i]][l];
        int d = get(a) ;
        if(good[d]) adde(p[i] , good[d] , l) ;
        if(sid[i] != -1) adde(good[sid[i]] , p[i] , l) ;
    }
}
int qu[M] , dis[N + M];

pii z[M * 2];
int zid = 0;

void pb(int u,int val) {
    ++zid ;
    z[zid] = {u , qu[val]} ;
    qu[val] = zid;
    return ;
}
int calc(int* head,edge* Ed) {
    memset(qu , -1 , sizeof(qu)) ;
    for(int i = 1;i <= ncnt;i++) dis[i] = 0;
    dis[1] = M - 1;
    zid = 0;
    pb(1 , dis[1]) ;
    // printf("------\n");
    for(int i = M - 1 ; i >= 0 ; i--) {
        while(qu[i] != -1) {
            int t = qu[i];
            qu[i] = z[t].second ;
            int u = z[t].first ;
            if(dis[u] != i) continue ;

            // printf("%d , %d\n" , u , dis[u]) ;
            for(int j = head[u] ; j != -1 ; j = Ed[j].nx) {
                int v = Ed[j].to;
                int c = Ed[j].c;
                // printf("  %d %d\n",v,c) ;
                if(dis[v] < min(dis[u] , c)) {
                    dis[v] = min(dis[u] , c);
                    pb(v , dis[v]) ;
                }
            }
        }
    }
    return *min_element(dis + 1 , dis + n + 1) ;
}
int main() {
    ios::sync_with_stdio(false) ; cin.tie(0) ;
    memset(head,-1,sizeof(head)) ;
    memset(head2,-1,sizeof(head2)) ;
    cin >> n;
    for(int i = 1;i <= n;i++)  {
        cin >> s[i];
        p.push_back(i);
    }
    if(n == 1) {
        cout << s[1].size() << '\n' ;
        return 0;
    }
    sort(p.begin() , p.end() , [&](int x,int y) {
        return s[x].size() > s[y].size() ;
    });

    int d = 1e9;
    int c = 0;
    for(int i = 1;i <= n;i++) {
        d = min(d , (int)s[i].size()) ;
        c = max(c , (int)s[i].size()) ;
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
    ncnt = n;

    // cerr << "OK" << endl ;
    for(int i = c;i >= 1;i--) {
        work(i) ;
    }
    
    // cerr << "OK" << endl ;

    int rs = calc(head , Ed) ;
    rs = min(rs , calc(head2 , Ed2)) ;
    cout << rs << '\n' ;

    return 0;
}