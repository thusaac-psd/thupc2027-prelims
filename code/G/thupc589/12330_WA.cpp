#include <map>
#include <queue>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
using ll = long long;
const int N = 6e5 + 5, M = 6e5 + 5;
int n, m, s, tcnt, vcnt, ecnt, tid[N], deg[N];
bool vis1[N], vis2[N], vist[N], out[M], vvis[N];
ll ans;
map < pair < int, int >, int > mp;
struct Graph{
    int cnt, head[N];
    struct node{
        int v, w, nxt;
        node(int _v = 0, int _w = 0, int _nxt = 0): v(_v), w(_w), nxt(_nxt) {}
    }e[M];
    void add_edge(int u, int v, int w){
        e[++cnt] = node(v, w, head[u]);
        head[u] = cnt;
    }
}g1, g2;
struct edge{
    int u, v, w;
    edge(int _u = 0, int _v = 0, int _w = 0): u(_u), v(_v), w(_w) {}
}e[M];
void bfs1(){
    queue < int > q;
    while (!q.empty()){
        q.pop();
    }
    q.push(s);
    vis1[s] = true;
    while (!q.empty()){
        int u = q.front();
        q.pop();
        for (int i = g1.head[u]; i; i = g1.e[i].nxt){
            int v = g1.e[i].v;
            if (vis1[v]){
                continue;
            }
            vis1[v] = true;
            q.push(v);
        }
    }
}
void bfs2(){
    queue < int > q;
    while (!q.empty()){
        q.pop();
    }
    for (int i = 1; i <= tcnt; i++){
        q.push(tid[i]);
        vis2[tid[i]] = true;
    }
    while (!q.empty()){
        int u = q.front();
        q.pop();
        for (int i = g2.head[u]; i; i = g2.e[i].nxt){
            int v = g2.e[i].v;
            if (vis2[v]){
                continue;
            }
            vis2[v] = true;
            q.push(v);
        }
    }
}
int main(){
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++){
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        g1.add_edge(u, v, w);
        g2.add_edge(v, u, w);
    }
    scanf("%d%d", &s, &tcnt);
    for (int i = 1; i <= tcnt; i++){
        scanf("%d", &tid[i]);
        vist[tid[i]] = true;
    }
    bfs1();
    bfs2();
    for (int u = 1; u <= n; u++){
        for (int i = g1.head[u]; i; i = g1.e[i].nxt){
            int v = g1.e[i].v;
            if (!vis1[u] || !vis2[v]){
                out[i] = true;
                continue;
            }
            // printf("%d %d\n", u, v);
            if (mp.count(make_pair(v, u))){
                if (g1.e[i].w < g1.e[mp[make_pair(v, u)]].w){
                    out[i] = true;
                    ans += g1.e[i].w;
                    mp[make_pair(u, v)] = i;
                }
                else{
                    out[mp[make_pair(v, u)]] = true;
                    ans += g1.e[mp[make_pair(v, u)]].w;
                    mp[make_pair(v, u)] = i;
                }
            }
        }
    }
    for (int u = 1; u <= n; u++){
        for (int i = g1.head[u]; i; i = g1.e[i].nxt){
            if (out[i]){
                continue;
            }
            int v = g1.e[i].v, w = g1.e[i].w;
            if (!vist[u] && !vist[v]){
                e[++ecnt] = edge(u, v, w);
                deg[u]++, deg[v]++;
                vvis[u] = vvis[v] = true;
            }
            else if (!vist[u]){
                e[++ecnt] = edge(u, n + 1, w);
                deg[u]++, deg[n + 1]++;
                vvis[u] = vvis[n + 1] = true;
            }
            else if (!vist[v]){
                e[++ecnt] = edge(n + 1, v, w);
                deg[n + 1]++, deg[v]++;
                vvis[n + 1] = vvis[v] = true;
            }
        }
    }
    for (int i = 1; i <= n + 1; i++){
        if (vvis[i]){
            vcnt++;
        }
    }
    int targ = ecnt - vcnt + 1;
    sort(e + 1, e + ecnt + 1, [](const edge &a, const edge &b){
        return a.w < b.w;
    });
    // printf("cc %d %d\n", ecnt, vcnt);
    for (int i = 1; i <= ecnt; i++){
        if (!targ){
            break;
        }
        int u = e[i].u, v = e[i].v, w = e[i].w;
        // printf("%d %d %d\n", u, v, w);
        if (deg[u] > 1 && deg[v] > 1){
            ans += w;
            targ--;
            deg[u]--, deg[v]--;
            if (!targ){
                break;
            }
        }
    }
    printf("%lld\n", ans);
}