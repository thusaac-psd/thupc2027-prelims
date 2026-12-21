#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second

const int N = 3e5+10,mod = 998244353;

ll qpow(ll a,ll b)
{
    ll ret=1;
    while(b)
    {
        if(b&1) ret = ret*a % mod;
        a = a*a % mod;
        b >>= 1;
    }
    return ret;
}

int n,m;

void solve()
{
    cin >> n;
    int m=(n+1)/2;
    cout << m << endl;
    int mid=n/2;
    for(int i=1;i<=m;i++)
    {
        cout << i << ' ' << mid+i << endl;
    }
    string s;
    cin >> s;s = ' ' + s;
    if(s[1] == '1' && s[m] == '1')
    {
        assert(n&1);
        cout << (n+1)/2 << endl;
        return;
    }
    assert(s[1] != '0' || s[m] != '0');
    if(s[1] == '1')
    {
        for(int i=1;i<=m;i++)
        {
            if(s[i] == '1') continue;
            cout << i-1 << endl;
            return;
        }
    }
    else
    {
        assert(s[m] == '1');
        for(int i=m;i>=1;i--)
        {
            if(s[i] == '1') continue;
            cout << mid+i+1 << endl;
            return;
        }
    }

}
void init()
{

}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin >> T;
    while(T--)
    {
        solve();
        init();
    }
}