#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
const int MAXN = 2000005;
const long long inf = 1e18;
int T,n,a[MAXN];
long long mx1[MAXN],se1[MAXN],f1[MAXN],mx2[MAXN],se2[MAXN],f2[MAXN],ans;
vector <int> g[MAXN];
inline void dfs1(int pos,int fa){
    mx1[pos] = se1[pos] = mx2[pos] = se2[pos] = 0;
    for(int i = 0;i < g[pos].size();i++){
        int u = g[pos][i];
        if(u != fa){
            dfs1(u,pos);
            long long tmp = f1[u] + max(0,a[pos] - a[u]);
            if(tmp > mx1[pos]){
                se1[pos] = mx1[pos];
                mx1[pos] = tmp;
            }
            else if(tmp > se1[pos]){
                se1[pos] = tmp;
            }
            tmp = f2[u] + max(0,a[u] - a[pos]);
            if(tmp > mx2[pos]){
                se2[pos] = mx2[pos];
                mx2[pos] = tmp;
            }
            else if(tmp > se2[pos]){
                se2[pos] = tmp;
            }
        }
    }
    f1[pos] = max(mx1[pos],(long long)a[pos]);
    f2[pos] = max(mx2[pos],(long long)(-a[pos]));
}
inline void dfs2(int pos,int fa,long long x1,long long x2){
    ans = min(ans,max((long long)abs(a[pos]),max(f1[pos],x1) + max(f2[pos],x2)));
    for(int i = 0;i < g[pos].size();i++){
        int u = g[pos][i];
        if(u != fa){
            long long tmp1;
            if(f1[u] + max(0,a[pos] - a[u]) == mx1[pos]){
                tmp1 = se1[pos];
            }
            else{
                tmp1 = mx1[pos];
            }
            long long tmp2;
            if(f2[u] + max(0,a[u] - a[pos]) == mx2[pos]){
                tmp2 = se2[pos];
            }
            else{
                tmp2 = mx2[pos];
            }
            ans = min(ans,max((long long)abs(a[pos]),max(max(x1,max(tmp1,(long long)a[pos])),f1[u]) + max(max(x2,max(tmp2,(long long)(-a[pos]))),f2[u])));
            tmp1 = max(x1,max(tmp1,(long long)(-a[pos])));
            tmp2 = max(x2,max(tmp2,(long long)a[pos]));
            dfs2(u,pos,tmp1 + abs(a[u] - a[pos]),tmp2 = abs(a[pos] - a[u]));
        }
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> T;
    while(T--){
        cin >> n;
        for(int i = 1;i <= n;i++){
            g[i].clear();
            cin >> a[i];
        }
        for(int i = 1;i < n;i++){
            int u,v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        ans = inf;
        dfs1(1,0);
        dfs2(1,0,0,0);
        cout << ans << '\n';
    }
    return 0;
}