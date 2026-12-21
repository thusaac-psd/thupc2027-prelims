#include<iostream>
using namespace std;
#define int long long
const int N = 1e5 + 5;

int n,a[N];

signed main()
{
    cin >> n; int m = (n + 1) / 2; cout << m << '\n';
    for(int i=1;i<=m;i++) cout << i << " " << i + m - 1 << '\n';
    string s; cin >> s; for(int i=1;i<=n;i++) a[i] = s[i-1] - '0';
    int x = 0, y = 0;
    for(int i=1;i<=m;i++) if(a[i] == 1) {if(x == 0) x = i; y = i;}
    int ans = 0;
    if(x == 0) ans = 2 * m;
    else if(y == m) ans = x + m - 1;
    else ans = y;
    cout << ans << '\n';
    return 0;
}