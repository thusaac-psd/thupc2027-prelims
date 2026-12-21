#include <bits/stdc++.h>
#define rep(i,j,n) for (int i=j;i<=n;++i)
using namespace std;

int main() {
    cin.tie(0),cout.tie(0);ios::sync_with_stdio(0);
    int T;cin >> T;
    while (T--) {
        string a,b;cin >> a >> b;
        if ((a.size()&1)!=(b.size()&1)) cout << "0";
        else {
            int cnt1[26],cnt2[26];memset(cnt1,0,sizeof(cnt1)),memset(cnt2,0,sizeof(cnt2));
            for (const auto x:a) cnt1[x-'a']++;
            for (const auto x:b) cnt2[x-'a']++;
            bool flag = true;
            rep(i,0,25) {
                if ((cnt1[i]&1)!=(cnt2[i]&1)) {
                    flag = false;
                    cout << "0";
                    break;
                }
            }
            if (flag) cout << "1";
        }
    }
    return 0;
}