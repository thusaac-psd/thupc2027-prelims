#include<bits/stdc++.h>
using namespace std;
// #define fileio
#define IOS
void ___()
{
#ifdef fileio
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
#ifdef IOS
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    #define endl '\n'
#endif
}
#define ll long long
typedef pair<int,int> pii;
const int _mxn=1e6+5;
string a,b;
int na,nb,cnta[30],cntb[30];
int main()
{
    ___();
    int _;
    cin>>_;
    while(_--)
    {
        memset(cnta,0,sizeof(cnta));
        memset(cntb,0,sizeof(cntb));
        cin>>a>>b;
        na=a.size(),nb=b.size();
        if(abs(na-nb)%2)
        {
            cout<<0;
            continue;
        }
        for(int i=0;i<na;i++)
            cnta[a[i]-'a']++;
        for(int i=0;i<nb;i++)
            cntb[b[i]-'a']++;
        int ans=1;
        for(int i=0;i<26;i++)
        {
            if(abs(cnta[i]-cntb[i])%2)
            {
                ans=0;
                break;
            }
        }
        cout<<ans;
    }
    cout<<endl;
    return 0;
}