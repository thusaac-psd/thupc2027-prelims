#include<bits/stdc++.h>
#define ll long long
#define mdd 998244353
using namespace std;
ll n,m,t,cnt[30];
string st;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>t;
    for(int ii=1;ii<=t;ii++)
    {
        memset(cnt,0,sizeof(cnt));
        cin>>st;
        n=st.size();
        for(int i=0;i<n;i++)cnt[st[i]-'a']^=1;
        cin>>st;
        n=st.size();
        for(int i=0;i<n;i++)cnt[st[i]-'a']^=1;
        for(int i=0;i<26;i++)if(cnt[i]==1){cout<<0;goto gg;}
        cout<<1;
        gg:;
    }
    cout<<'\n';
    return 0;
}