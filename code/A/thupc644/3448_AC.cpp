#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n; cin >> n;
    string ans = "";
    while(n--)
    {
        string a,b; cin >> a >> b;
        int na = a.size(),nb = b.size();
        vector<int> w(26,0);
        for(int i = 0; i < nb; i++)
        {
            w[b[i]-'a']++;
        }
        for(int i = 0; i < na; i++)
        {
            w[a[i]-'a']--;
        }
        for(int i = 0; i < 26; i++)
        {
            w[i] = abs(w[i]);
        }
        bool r = 1;
        for(int i = 0; i < 26; i++)
        {
            if(w[i]&1) r = 0;
        }
        if(r) ans = ans+'1';
        else ans = ans+'0';
    }
    cout << ans << endl;

}

signed main()
{
    int T = 1;
    //cin >> T;
    while(T--) solve();

    return 0;
}