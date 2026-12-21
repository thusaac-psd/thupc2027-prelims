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
int a[N],b[N];
int ans;
int f[N][2][2];
int mx[N][2],se[N][2];
void dfs(int x,int fa) {
    b[x] = a[x] - a[fa];
    for (int i = head[x]; i; i = nxt[i]) {
        int y = ver[i];
        if (y == fa) continue;
        dfs(y,x);
        if (f[y][0][0] > f[x][0][0]) {
            f[x][0][1] = max(f[x][0][0],f[y][0][1]);
            f[x][0][0] = f[y][0][0];
        }
        else if (f[y][0][0] > f[x][0][1]) {
            f[x][0][1] = f[y][0][0];
        }
        else if (f[y][0][1] > f[x][0][1]) {
            f[x][0][1] = f[y][0][1];
        }
        
        if (f[y][1][0] > f[x][1][0]) {
            f[x][1][1] = max(f[x][1][0],f[y][1][1]);
            f[x][1][0] = f[y][1][0];
        }
        else if (f[y][1][0] > f[x][1][1]) {
            f[x][1][1] = f[y][1][0];
        }
        else if (f[y][1][1] > f[x][1][1]) {
            f[x][1][1] = f[y][1][1];
        }
        // f[x][0][0] = max(f[x][0][0],f[y][0][0]);
        // f[x][0][1] = max(f[x][0][1],f[y][0][1]);
        // f[x][1][0] = max(f[x][1][0],f[y][1][0]);
        // f[x][1][1] = max(f[x][1][1],f[y][1][1]);
    }
    if (x == 1) {
        ans += f[x][0][1] + f[x][1][1];
        b[x] = b[x] + f[x][0][1] - f[x][1][1];
        f[x][0][0] -= f[x][0][1];
        f[x][1][0] -= f[x][1][1];
        if (b[x] > 0) {
            ans += max(b[x] - f[x][1][0],0ll) + f[x][0][0] + f[x][1][0];
        }
        else {
            ans += max(-b[x] - f[x][0][0],0ll) + f[x][0][0] + f[x][1][0];
        }
        // cout << "x = " << x << " b[x] = " << b[x] << " f = " << f[x][0][0] << "," << f[x][0][1] << "," << f[x][1][0] << "," << f[x][1][1] << "\n";
        return;
    }
    if (b[x] > 0) {
        if (b[x] >= f[x][1][0]) {
            ans += f[x][1][0];
            b[x] -= f[x][1][0];
            f[x][1][0] = f[x][1][1] = 0;
            f[x][0][0] += b[x];
        }
        else if (b[x] >= f[x][1][1]) {
            ans += b[x];
            f[x][1][0] -= b[x];
            f[x][1][1] = 0;
        }
        else {
            ans += b[x];
            f[x][1][0] -= b[x];
            f[x][1][1] -= b[x];
        }
    }
    else {
        b[x] = -b[x];
        if (b[x] >= f[x][0][0]) {
            ans += f[x][0][0];
            b[x] -= f[x][0][0];
            f[x][0][0] = f[x][0][1] = 0;
            f[x][1][0] += b[x];
        }
        else if (b[x] >= f[x][0][1]) {
            ans += b[x];
            f[x][0][0] -= b[x];
            f[x][0][1] = 0;
        }
        else {
            ans += b[x];
            f[x][0][0] -= b[x];
            f[x][0][1] -= b[x];
        }
    }
    // cout << "x = " << x << " b[x] = " << b[x] << " f = " << f[x][0][0] << "," << f[x][0][1] << "," << f[x][1][0] << "," << f[x][1][1] << "\n";
}
int solve() {
    n = read();
    for (int i = 1; i <= n; i++) {
        a[i] = read();
        f[i][0][0] = f[i][0][1] = f[i][1][0] = f[i][1][1] = 0;
        mx[i][0] = mx[i][1] = se[i][0] = se[i][1] = 0;
    }
    fill(head + 1,head + n + 1,0),tot = 0;
    for (int i = 1; i < n; i++) {
        int x = read(),y = read();
        add(x,y),add(y,x);
    }
    ans = 0;
    dfs(1,0);
    // ans += mx[1][0] + mx[1][1];
    return ans;
}
signed main() {
    T = read();
    while (T--) {
        cout << solve() << "\n";
    }
    return 0;
}