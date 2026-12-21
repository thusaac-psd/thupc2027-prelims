#include<bits/stdc++.h>
using namespace std;
#define int long long
#ifdef _WIN32
    #define getchar _getchar_nolock
#else
    #define getchar getchar_unlocked
#endif
inline int read() {
    int x=0,f=1;char chr=getchar();
    while (chr<'0'||'9'<chr){if(chr=='-')f=-f;chr=getchar();}
    while ('0'<=chr&&chr<='9'){x=x*10+chr-'0';chr=getchar();}
    return x*f;
}
const int N = 2e6 + 10;
int ver[2 * N],nxt[2 * N],head[N],tot = 0;
void add(int x,int y) {
    ver[++tot] = y,nxt[tot] = head[x],head[x] = tot;
}
int T;
int n;
int a[N];
int ans;
struct Node {
    int cnt[2]; // + / -
    #define cnt(i) node[i].cnt
} node[N];
void dfs(int x,int fa) {
    vector<int> now[2];
    for (int i = head[x]; i; i = nxt[i]) {
        int y = ver[i];
        if (y == fa) continue;
        dfs(y,x);
        now[0].push_back(cnt(y)[0]);
        now[1].push_back(cnt(y)[1]);
    }
    if (now[0].size() == 0) {
        if (a[x] < 0) {
            cnt(x)[0] += -a[x];
        }
        else {
            cnt(x)[1] += a[x];
        }
        // cout << "x = " << x << " cnt(x)[0] = " << cnt(x)[0] << " cnt(x)[1] = " << cnt(x)[1] << " ans = " << ans << "\n";
        return;
    }
    if (now[0].size() == 1) {
        if (a[x] < 0) {
            cnt(x)[0] += max(now[0][0],-a[x]);
            ans += now[1][0];
        }
        else {
            ans += now[0][0];
            cnt(x)[1] += max(now[1][0],a[x]);
        }
        // cout << "x = " << x << " cnt(x)[0] = " << cnt(x)[0] << " cnt(x)[1] = " << cnt(x)[1] << " ans = " << ans << "\n";
        return;
    }
    sort(now[0].begin(),now[0].end(),greater<int>());
    sort(now[1].begin(),now[1].end(),greater<int>());
    a[x] = a[x] + now[0][1] - now[1][1];
    cnt(x)[0] += now[0][1];
    cnt(x)[1] += now[1][1];
    now[0][0] -= now[0][1];
    now[1][0] -= now[1][1];
    if (a[x] < 0) {
        cnt(x)[0] += max(now[0][0],-a[x]);
        ans += now[1][0];
    }
    else {
        ans += now[0][0];
        cnt(x)[1] += max(now[1][0],a[x]);
    }
    // cout << "x = " << x << " cnt(x)[0] = " << cnt(x)[0] << " cnt(x)[1] = " << cnt(x)[1] << " ans = " << ans << "\n";
}
int solve() {
    n = read();
    for (int i = 1; i <= n; i++) {
        a[i] = read();
        cnt(i)[0] = cnt(i)[1] = 0;
    }
    fill(head + 1,head + n + 1,0),tot = 0;
    for (int i = 1; i < n; i++) {
        int x = read(),y = read();
        add(x,y),add(y,x);
    }
    ans = 0;
    dfs(1,0);
    ans += cnt(1)[0] + cnt(1)[1];
    return ans;
}
signed main() {
    T = read();
    while (T--) {
        cout << solve() << "\n";
    }
    return 0;
}