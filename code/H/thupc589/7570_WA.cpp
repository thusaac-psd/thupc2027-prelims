#include <cmath>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
using ll = long long;
const int N = 2e6 + 5;
int t, n, cnt, head[N];
ll a[N], ans;
struct node{
    int v, nxt;
}e[N << 1];
void add_edge(int u, int v){
    e[++cnt] = (node){v, head[u]};
    head[u] = cnt;
}
void clear(){
    for (int i = 1; i <= cnt; i++){
        e[i].v = e[i].nxt = 0;
    }
    cnt = 0;
    for (int i = 1; i <= n; i++){
        head[i] = 0;
    }
    ans = 0;
}
void dfs(int u, int fa){
    int max1 = 0, smax1 = 0, max2 = 0, smax2 = 0;
    for (int i = head[u]; i; i = e[i].nxt){
        int v = e[i].v;
        if (v == fa){
            continue;
        }
        dfs(v, u);
    }
    for (int i = head[u]; i; i = e[i].nxt){
        int v = e[i].v;
        if (v == fa){
            continue;
        }
        if (a[v] < 0){
            if (-a[v] >= -a[max2]){
                smax2 = max2, max2 = i;
            }
            else if (-a[v] >= -a[smax2]){
                smax2 = i;
            }
        }
        if (a[v] > 0){
            if (a[v] >= a[max1]){
                smax1 = max1, max1 = i;
            }
            else if (a[v] >= a[smax1]){
                smax1 = i;
            }
        }
    }
    if (smax1 != 0){
        int pos = a[smax1];
        ans += pos;
        a[u] -= pos;
        for (int i = head[u]; i; i = e[i].nxt){
            int v = e[i].v;
            if (v == fa || a[v] <= 0){
                continue;
            }
            if (i != max1){
                a[v] = 0;
            }
            else{
                a[v] -= pos;
            }
        }
    }
    if (smax2 != 0){
        int pos = -a[smax2];
        ans += pos;
        a[u] += pos;
        for (int i = head[u]; i; i = e[i].nxt){
            int v = e[i].v;
            if (v == fa || a[v] >= 0){
                continue;
            }
            if (a[v] < 0 && i != max2){
                a[v] = 0;
            }
            else{
                a[v] += pos;
            }
        }
    }
    if (a[u] > 0){
        a[max1] = max(0ll, a[max1] - a[u]);
    }
    if (a[u] < 0){
        a[max2] = min(0ll, a[max2] - a[u]);
    }
}
int main(){
    scanf("%d", &t);
    while (t--){
        clear();
        scanf("%d", &n);
        for (int i = 1; i <= n; i++){
            scanf("%lld", &a[i]);
        }
        for (int i = 1; i < n; i++){
            int u, v;
            scanf("%d%d", &u, &v);
            add_edge(u, v), add_edge(v, u);
        }
        dfs(1, 0);
        for (int i = 1; i <= n; i++){
            if (a[i] > 0){
                ans += a[i];
            }
            else{
                ans -= a[i];
            }
        }
        printf("%lld\n", ans);
    }
}