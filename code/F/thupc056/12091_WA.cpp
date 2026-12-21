// Think TWICE, code ONCE
#include <bits/stdc++.h>
#define ll long long
using namespace std;
inline ll Read() {
    int sig = 1; ll num = 0; char c = getchar();
    while(!isdigit(c)) { if(c == '-') sig = -1; c = getchar(); }
    while(isdigit(c)) num = (num << 3) + (num << 1) + (c ^ 48), c = getchar();
    return num * sig;
}
void Write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) Write(x / 10);
    putchar((x % 10) ^ 48);
}
const int N = 200005;
int n, k;
ll a[N], b[64], c[64]; 
unordered_map<ll, ll> mp;
unordered_map<ll, set<int> > _mp;
vector<pair<ll, ll> > op;
void Solve() {
    int i; n = Read(), mp.clear(), op.clear();
    ll S = 0; for(i = 1; i <= n; i++) a[i] = Read(), S += a[i];
    for(i = 1; i <= n; i++) if(S % a[i]) { printf("No\n"); return ; }
    ll T = S; while(T % 2 == 0) T /= 2;
    for(i = 1; i <= n; i++) mp[a[i]]++;
    while(T < S) {
        int x = 0; ll R = T; vector<pair<ll, ll> > vec;
        while(true) {
            if(mp.count(R)) b[x] = mp[R], mp.erase(R);
            else b[x] = 0;
            if(R % 3) break;
            R /= 3, x++;
        }
        ll req = 0;
        for(i = 0; i <= x; i++) {
            req = req * 3;
            ll t = min(req, b[i]);
            c[i] = b[i] - t, req -= t;
            if(!req) req = c[i] & 1, c[i] += c[i] & 1;
        }
        if(req) { printf("No\n"); return ; }
        for(i = x; i >= 0; i--, R *= 3) {
            assert(c[i] % 2 == 0 && b[i] - c[i] >= 0 && (b[i] - c[i]) % 3 == 0);
            while(c[i] > 0) op.emplace_back(R, 2), mp[R * 2]++, b[i] -= 2, c[i] -= 2;
            if(i) while(b[i] > 0) op.emplace_back(R, 3), b[i - 1]++, b[i] -= 3;
        }
        T *= 2;
    }
    int x = 0; ll R = T;
    while(true) {
        if(mp.count(R)) b[x] = mp[R], mp.erase(R);
        else b[x] = 0;
        if(R % 3) break;
        R /= 3, x++;
    }
    for(i = x; i; i--, R *= 3) {
        if(b[i] % 3) { printf("No\n"); return ; }
        while(b[i] > 0) op.emplace_back(R, 3), b[i - 1]++, b[i] -= 3;
    }
    printf("Yes\n");
    Write(op.size()), putchar('\n'), _mp.clear();
    for(i = 1; i <= n; i++) _mp[a[i]].emplace(i);
    for(auto v : op) {
        int t = v.second; vector<int> vec;
        while(t--) vec.emplace_back(*_mp[v.first].begin()), _mp[v.first].erase(_mp[v.first].begin());
        Write(vec.size()), putchar(' ');
        ll na = 0; for(auto w : vec) { Write(w), putchar(' '); na += a[w]; assert(a[w] == a[vec[0]]); }
        putchar('\n'), _mp[v.first * v.second].emplace(vec[0]), a[vec[0]] = na;
    }
}
int main() {
    int T = Read();
    while(T--) Solve();
}
/*
2 8 4 2 24 4 4 9 8 3 4
*/