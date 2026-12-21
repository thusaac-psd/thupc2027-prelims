#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;
const int p = 1000000007,MAXN = 2005;
int T,n,K,a[MAXN],dis[MAXN][MAXN],faid[MAXN][MAXN],val[MAXN],valtop,tot[MAXN][MAXN],cnt[MAXN << 1][MAXN],pw[MAXN],ans;
pair <int,int> pr[MAXN];
vector <int> g[MAXN],gid[MAXN];
inline int qpow(int x,int y){
    if(!y){
        return 1;
    }
    int ret = qpow(x,y >> 1);
    ret = 1LL * ret * ret % p;
    if(y & 1){
        ret = 1LL * ret * x % p;
    }
    return ret;
}
inline int rev(int x){
    return (x > n) ? (x - n) : (x + n);
}
inline void dfs1(int pos,int rt){
    for(int i = 0;i < g[pos].size();i++){
        int u = g[pos][i],w = gid[pos][i];
        if(w != rev(faid[rt][pos])){
            dis[rt][u] = dis[rt][pos] + 1;
            faid[rt][u] = w;
            dfs1(u,rt);
        }
    }
}
inline void dfs2(int pos,int rt,int x,int y){
    int tmp = lower_bound(val + 1,val + 1 + valtop,x) - val;
    int prod = 1;
    if(tmp <= valtop && val[tmp] == x){
        if(!K){
            ans = (ans + 1LL * y * (pw[tot[pos][tmp]] + p - 1)) % p;
        }
        else{
            for(int i = 0;i < g[pos].size();i++){
                int u = g[pos][i],w = gid[pos][i];
                if(w != rev(faid[rt][pos])){
                    prod = 1LL * prod * (cnt[rev(w)][tmp] + 1) % p;
                }
            }
            ans = (ans + 1LL * y * (prod + p - 1)) % p;
        }
    }
    for(int i = 0;i < g[pos].size();i++){
        int u = g[pos][i],w = gid[pos][i];
        if(w != rev(faid[rt][pos])){
            if(tmp <= valtop && val[tmp] == x){
                if(!K){
                    dfs2(u,rt,x + 1,1LL * y * pw[tot[pos][tmp]] % p);
                }
                else{
                    dfs2(u,rt,x + 1,1LL * y * prod % p * qpow(cnt[rev(w)][tmp] + 1,p - 2) % p);
                }
            }
            else{
                dfs2(u,rt,x + 1,y);
            }
        }
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> T;
    while(T--){
        cin >> n >> K;
        for(int i = 1;i <= n;i++){
            g[i].clear();
            gid[i].clear();
        }
        for(int i = 1;i < n;i++){
            int u,v;
            cin >> u >> v;
            g[u].push_back(v);
            gid[u].push_back(i);
            g[v].push_back(u);
            gid[v].push_back(n + i);
        }
        for(int i = 1;i <= n;i++){
            cin >> a[i];
            pr[i] = {a[i],i};
            val[i] = a[i];
        }
        for(int i = 1;i <= n;i++){
            dfs1(i,i);
        }
        ans = n;
        if(K > 0 || (K & 1)){
            for(int i = 1;i <= n;i++){
                for(int j = i + 1;j <= n;j++){
                    ans += (abs(a[i] - a[j]) == dis[i][j] + K);
                }
            }
            cout << ans << '\n';
            continue;
        }
        sort(pr + 1,pr + 1 + n);
        sort(val + 1,val + 1 + n);
        valtop = unique(val + 1,val + 1 + n) - val - 1;
        for(int i = 1;i <= n;i++){
            for(int j = 1;j <= n;j++){
                tot[i][j] = 0;
            }
        }
        for(int i = 1;i <= (n << 1);i++){
            for(int j = 1;j <= n;j++){
                cnt[i][j] = 0;
            }
        }
        pw[0] = 1;
        for(int i = 1;i <= n;i++){
            pw[i] = (pw[i - 1] << 1) % p;
        }
        for(int i = n;i;i--){
            int id = pr[i].second;
            dfs2(id,id,a[id] + (K >> 1),1);
            int to = lower_bound(val + 1,val + 1 + valtop,a[id]) - val;
            for(int j = 1;j <= n;j++){
                if(dis[id][j] == -(K >> 1)){
                    tot[j][to]++;
                    if(j != id){
                        cnt[faid[id][j]][to]++;
                    }
                }
            }
        }
        cout << ans << '\n';
    }
    return 0;
}