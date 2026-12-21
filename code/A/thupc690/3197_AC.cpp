#include<bits/stdc++.h>
using namespace std;
#define homo_number 114514
#define mod 998244353
//#define mod 1000000007
//#define int long long
int tc,a[130];
string s,t;
void solve()
{
    cin>>s>>t;
    memset(a,0,sizeof(a));
    for(int i = 0; i < s.size(); i++) a[s[i]]++;
    for(int i = 0; i < t.size(); i++) a[t[i]]++;
    for(int i = 'a'; i <= 'z'; i++)
    {
        if(a[i]&1)
        {
            cout<<"0";
            return;
        }
    }
    cout<<"1";
    return;
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>tc;
    while(tc--) solve();
    return 0;
}