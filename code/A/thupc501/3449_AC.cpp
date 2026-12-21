#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second
#define SZ(x) ((int)(x).size())
typedef vector<int> VI;
typedef long long ll;
typedef pair<int,int> PII;
const ll MOD=998244353;
// head
int cnt1[30],cnt2[30];
signed main()
{
    cin.tie(nullptr);
    ios::sync_with_stdio(false);

    int T;cin>>T;
    while(T--)
    {
        string s,t;cin>>s>>t;
        int n=s.length(),m=t.length();
        memset(cnt1,0,sizeof(cnt1));memset(cnt2,0,sizeof(cnt2));
        for(int i=0;i<n;i++) cnt1[s[i]-'a']++;
        for(int i=0;i<m;i++) cnt2[t[i]-'a']++;
        bool flag=true;
        for(int i=0;i<26;i++) if((cnt1[i]&1)!=(cnt2[i]&1)) {flag=false;break;}
        if(flag) cout<<1;
        else cout<<0;
    }
}