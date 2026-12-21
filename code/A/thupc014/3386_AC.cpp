#include <bits/stdc++.h>
using namespace std;
void Ios(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
#define REP(i,a,b) for(int (i)=(a);(i)<=(b);(i)++)
#define DEP(i,a,b) for(int (i)=(a);(i)>=(b);(i)--)
#define fir first
#define sec second
#define pb push_back
#define pii pair<int,int>
#define all(x) x.begin(),x.end()
#define ll long long
#define int long long
#define umap unordered_map
const int maxn=5e5+10;
int cnt1[28],cnt2[28];
void solve()
{
    string s,t;
    cin>>s>>t;
    REP(i,0,27) cnt1[i]=cnt2[i]=0;
    for(int i=0;s[i];i++) cnt1[s[i]-'a']++;
    for(int i=0;t[i];i++) cnt2[t[i]-'a']++;
    REP(i,0,25)
    if((cnt1[i]-cnt2[i])&1)
    {
        cout<<0;
        return;
    }
    cout<<1;
}
//ba->ab 可以交换!
//aa->bb 可以连续两个赋值
signed main()
{
    Ios();
    int t;
    cin>>t;
    while(t--) solve();
}