#include <bits/extc++.h>

using namespace std;

#define ll long long

const int N = 1000005;

int n, k;
vector<int> e[N];
ll val[N];
ll a[N], l[N], r[N], h[N];
bool vis[N];
long long ans;

inline void dfs(int x,int fa) {
    ans+=max(0ll,h[x]-h[fa])+max(0ll,(h[x]-a[x])-(h[fa]-a[fa]));
    for(int y:e[x]) if(y!=fa) {
        dfs(y,x);
    }
    return ;
}

void work() {
    cin >> n;ans=0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        e[i].clear();
    }
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        e[a].push_back(b);
        e[b].push_back(a);
    }
    for (int i = 1; i <= n; i++) h[i] = max(a[i], 0ll);

    while (1) {
        bool flag = 0;
        for (int i = 1; i <= n; i++) {
            int fir = h[i], sec = h[i];
            for (auto v : e[i]) {
                if (h[v] > fir) {
                    sec = fir;
                    fir = h[v];
                } else if (h[v] > sec) {
                    sec = h[v];
                }
            }
            if (sec > h[i]) {
                h[i] = sec;
                flag = 1;
            }

            fir = h[i] - a[i], sec = h[i] - a[i];
            for (auto v : e[i]) {
                if (h[v] > fir) {
                    sec = fir;
                    fir = h[v];
                } else if (h[v] > sec) {
                    sec = h[v];
                }
            }
            if (sec > h[i] - a[i]) {
                flag = 1;
                assert(h[i] < sec - a[i]);
                h[i] = sec - a[i];
            }
        }
        if (!flag) break;
    }
    dfs(1,0);
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        work();
    }
    return 0;
}