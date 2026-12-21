#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
using ll=long long;
using PII=pair<int,int>;
using ld=long double;
using u32=unsigned int;
using u64=unsigned long long;
using i128=__int128_t;
mt19937_64 rnd(
    static_cast<u64>(
        chrono::steady_clock::now().time_since_epoch().count()
    )
);
const int mod=1e9+7;//998244353;
const ll inf=0x3f3f3f3f3f3f3f3f;//0x3f3f3f3f;
int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};
const ld PI = acos(-1);
const ld eps = 1e-12L;
const ld INF = numeric_limits<ld>::max();
ll ksm(ll m,ll k,int p)
{
    m%=p;
    ll ans=1LL%p;
    while(k)
    {
        if(k&1)ans=ans*m%p;
        m=m*m%p;
        k>>=1;
    }
    return ans;
}
void solve()
{
    string a,b;
    cin>>a>>b;
    vector<int> cnt(30);
    for(auto i:a)
    {
        cnt[i-'a']++;
    }
    for(auto i:b)
    {
        cnt[i-'a']++;
    }
    // vector<int> ans(n+10);
    for(char i='a';i<='z';i++)
    {
        if(cnt[i-'a']%2==1)
        {
            cout<<0;
            return;
        }
    }
    cout<<1;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t=1;
    cin>>t;
    while(t--)
    {
        solve();
    }
    return 0;
}