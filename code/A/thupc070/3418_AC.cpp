#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
using namespace std;

string s, t, ans;
int book[30], bk[30];
void mian() {
    cin >> s >> t;
    for(int i = 0; i < 26; ++i) book[i] = bk[i] = 0;
    for(int i = 0; i < s.length(); ++i) ++book[s[i] - 'a'];
    for(int i = 0; i < t.length(); ++i) ++bk[t[i] - 'a'];
    for(int i = 0; i < 26; ++i) if(book[i] % 2 != bk[i] % 2)    {
        cout << "0";
        return;
    }
    cout << "1";
}
int main() {
    #ifdef Kelly
        freopen("in", "r", stdin);
        freopen("out", "w", stdout);
        freopen("err", "w", stderr);
    #endif
    ios::sync_with_stdio(false), cin.tie(nullptr);
    int T = 1;  cin >> T;
    while(T--)  mian();
    return 0;
}