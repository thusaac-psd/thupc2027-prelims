#include<bits/stdc++.h>

using namespace std;

#define ll long long

string s,t;
int cnt[30],ct[30];

void solve()
{
    for(int i = 0;i <= 26;i++) cnt[i] = ct[i] = 0;
    cin >> s >> t;
    for(char ch : s) cnt[ch - 'a']++;
    for(char ch : t) ct[ch - 'a']++;
    for(int i = 0;i <= 25;i++) if((ct[i] & 1) != (cnt[i] & 1)) 
    {
        cout << 0;
        return;
    }
    cout << 1;
    return;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    int t;cin >> t;
    while(t--) solve();
    return 0;
}