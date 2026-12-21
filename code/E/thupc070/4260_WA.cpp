#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
using namespace std;

const int N = 100010;
string s;
int n, m, cnt[N], num;
int main() {
    cin >> n, m = (n + 1) / 2;
    cout << m << endl;
    for(int i = 1; i <= m; ++i) cout << i << " " << i + m - 1 << endl;
    cin >> s;
    for(int i = 0; i < m; ++i)  if(s[i] == '1') {
        ++cnt[i + 1], --cnt[i + m + 1], ++num;
    }
    for(int i = 1; i <= n; ++i) cnt[i] += cnt[i - 1];
    // cerr << num << endl;
    // for(int i = 1; i <= n; ++i) cerr << cnt[i] << " ";
    // cerr << endl;
    for(int i = 1; i <= n; ++i) if(cnt[i] == num)   {cout << i << endl; break;}
    return 0;
}