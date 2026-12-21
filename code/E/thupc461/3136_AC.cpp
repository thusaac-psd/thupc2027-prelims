#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<ll, ll> pii;
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define eb emplace_back

const ll N = 1e5 + 5;
const ll inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;

int n, m;
string s;

void slv() {
    cin >> n;
    m = (n + 1) / 2;
    cout << m << '\n';
    for (int i = 1; i <= m; i++)
        cout << i << ' ' << i + m - 1 << '\n';
    cout.flush();
    cin >> s;
    int c = 0;
    for (int i = 0; i < m; i++)
        c += (s[i] == '1');
    cout << (s[0] == '1' ? c : 2 * m - c) << '\n';
    cout.flush();
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    ll T = 1;
    // cin >> T;
    while (T--)
        slv();
    cerr << "time use:" << 1. * clock() / CLOCKS_PER_SEC << '\n';
    return 0;
}