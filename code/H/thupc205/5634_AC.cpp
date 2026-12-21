#include <bits/stdc++.h>
using namespace std;
typedef unsigned int uint;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef __int128 lll;
typedef __float128 lld;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int MOD = 998244353;
#define len(x) ((int)x.size())
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
template <typename T> using maxpq = priority_queue<T>;
template <typename T> using minpq = priority_queue<T, vector<T>, greater<T>>;

char inputbuf[1 << 23], *p1 = inputbuf, *p2 = inputbuf;
#define gc() (p1 == p2 and (p2 = (p1 = inputbuf) + fread(inputbuf, 1, 1 << 21, stdin), p1 == p2)? EOF: *p1++)
inline ll read(){
    ll x = 0; int s = 1; char ch = gc();
    for (; ch < '0' or ch > '9'; ch = gc()) if (ch == '-') s = -1;
    for (; ch >= '0' and ch <= '9'; ch = gc()) x = x * 10 + ch - '0';
    return x * s;
}

int n, a[2000005];
vector <int> e[2000005];

ll tp1[2000005], tp2[2000005];
void dfs(int u, int lst){
    int cnt = 0;
    vector <ll> tps;
    tp1[u] = tp2[u] = a[u] >= 0? 0: -a[u];
    for (auto v: e[u]) if (v != lst){
        dfs(v, u);
        cnt++;

        if (tp1[v] > tp1[u]){
            tp2[u] = tp1[u];
            tp1[u] = tp1[v];
        } else if (tp1[v] > tp2[u]){
            tp2[u] = tp1[v];
        }
        if (tp2[v] > tp1[u]){
            tp2[u] = tp1[u];
            tp1[u] = tp2[v];
        } else if (tp2[v] > tp2[u]){
            tp2[u] = tp2[v];
        }
    }

    ll t = a[u] - a[lst];

    if (t >= 0){
        tp1[u] += t;
    } else {
        tp2[u] -= -t;
    }
}

void solve(int tid){
    n = read();
    for (int i = 1; i <= n; i++) a[i] = read();

    for (int i = 1; i <= n; i++) e[i].clear();

    for (int i = 0; i < n - 1; i++){
        int u = read(), v = read();
        e[u].push_back(v);
        e[v].push_back(u);
    }

    a[0] = 0;
    dfs(1, 0);

    cout << tp2[1] + tp1[1] << endl;
}

int main(){
    int t = read();
    for (int i = 0; i < t; i++) solve(i);
    return 0;
}