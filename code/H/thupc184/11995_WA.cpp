#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int n, head[N], nxt[N << 1], to[N << 1], idx, P[N], _N[N];
int a[N], ans;

void add(int u, int v){
    to[++ idx] = v;
    nxt[idx] = head[u];
    head[u] = idx;
}

void dfs(int u, int fa){
    int sp = 0, tp = 0, sn = 0, tn = 0;
    for(int i = head[u] ; i ; i = nxt[i]){
        int v = to[i];
        if(v == fa) continue;
        dfs(v, u);
        
        if(P[v] > 0) {
            if(P[v] > sp) { 
                ans += sp; 
                sp = P[v]; 
            }
            else { 
                ans += P[v]; 
            }
            tp++;
        }
        
        if(_N[v] < 0) {
            if(_N[v] < sn) { 
                ans += -sn; 
                sn = _N[v]; 
            }
            else { 
                ans += -_N[v]; 
            }
            tn++;
        }
    }
    
    if(a[u] > 0) {
        if(a[u] > sp) { 
            ans += sp; 
            sp = a[u]; 
        }
        else { 
            ans += a[u]; 
        }
    }
    else if(a[u] < 0) {
        if(a[u] < sn) { 
            ans += -sn; 
            sn = a[u]; 
        }
        else { 
            ans += -a[u]; 
        }
    }
    
    if(a[u] == 0) {
        if(tp >= 2 && sp > 0) {
            ans -= (tp - 1) * sp; 
            ans += sp;
            sn = min(sn, -sp);
            sp = 0;
        }
        else if(tn >= 2 && sn < 0) {
            ans -= (tn - 1) * (-sn);
            ans += -sn;
            sp = max(sp, -sn);
            sn = 0;
        }
    }
    
    if(sp > 0 && sn < 0) {
        int tmp = min(sp, -sn);
        ans += tmp;
        sp -= tmp;
        sn += tmp;
    }
    
    P[u] = sp;
    _N[u] = sn;
}

void solve(){
    cin >> n;
    idx = 0;
    for(int i = 1 ; i <= n ; i ++){
        cin >> a[i];
        head[i] = 0;
    }
    for(int i = 1 ; i < n ; i ++){
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    ans = 0;
    dfs(1, 0);
    cout << ans + abs(P[1] + _N[1]) << '\n';
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while(T --) solve();
    return 0;
}
