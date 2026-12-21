#include <bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define pb push_back
#define pii pair<int, int>
using namespace std;

const int maxn = 1e6 + 5;
int cnt[maxn], n, m;
string s, t;

void solve(){
    cin >> s >> t;
    n = s.size(); s = " " + s;
    m = t.size(); t = " " + t;
    for(int i = 0; i < 26; i++) cnt[i] = 0;
    for(int i = 1; i <= n; i++) cnt[s[i] - 'a']++;
    for(int i = 1; i <= m; i++) cnt[t[i] - 'a']++;
    for(int i = 0; i < 26; i++) if(cnt[i] & 1) return cout << "0", void();
    cout << "1";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int t; cin >> t; while(t--) solve();

    return 0;
}