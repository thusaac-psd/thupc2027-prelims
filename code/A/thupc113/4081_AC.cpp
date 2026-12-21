#include <bits/stdc++.h>
#define fi first
#define se second
#define eb(x) emplace_back(x)
#define pb(x) push_back(x)
#define ls(x) (tr[x].ls)
#define rs(x) (tr[x].rs)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef long double ldb;
typedef __int128 i128;
using pi = pair<int, int>;
const int N = 1e6 + 10, C = 30;
int n, totA[C], totB[C];
char s[N];

void solve() {
    memset(totA, 0, sizeof(totA));
    memset(totB, 0, sizeof(totB));
    cin >> s + 1;
    n = strlen(s + 1);
    for(int i = 1; i <= n; i++) totA[s[i] - 'a']++;
    cin >> s + 1;
    n = strlen(s + 1);
    for(int i = 1; i <= n; i++) totB[s[i] - 'a']++;   
    bool ilg = 0;
    for(int i = 0; i < 26; i++) {
        if(totA[i] % 2 != totB[i] % 2) ilg = 1;
    } 
    if(ilg) cout << 0;
    else cout << 1;
}

int main()
{
    //freopen("sample.in", "r", stdin);
    //freopen("sample.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}