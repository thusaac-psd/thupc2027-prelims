#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define mp make_pair
#define pb push_back
#define FIO(x) freopen(x ".in", "r", stdin); freopen(x ".out", "w", stdout);

string a,b;
int mian()
{
    cin>>a>>b;
    int cnt[26]={0};
    for(int i=0;i<a.size();i++)
        cnt[a[i]-'a']++;
    for(int i=0;i<b.size();i++)
        cnt[b[i]-'a']--;
    for(int i=0;i<=25;i++)
    {
        if(cnt[i]%2!=0)
        {
            cout<<"0";
            return 0;
        }
    }
    cout<<"1";
    return 0;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t=1;
    cin>>t;
    for(int i=1;i<=t;i++)
        mian();
    return 0;
}