#include<bits/stdc++.h>
#define int long long
#define cen cout << endl
#define c1 cout << 1 << " "
#define cs cout << " "
using namespace std;
signed main() {
    int n;cin >> n;
    for (int i=1;i<=n;i++) {
        vector<int> cnt(256,0);
        string s,t;cin >> s >> t;
        for (char c:s)cnt[c]++;
        for (char c:t)cnt[c]--;
        bool flag=1;
        for (int i='a';i<='z';i++)if (cnt[i]%2)flag=0;
        cout << flag;
    }
    return 0;
}