#include <bits/stdc++.h>
using namespace std;
const int N=1e6+10;
const int M=30;
int T,na,nb,ok=1,cntA[M],cntB[M];
char a[N],b[N];
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    for(cin>>T;T--;ok=1)
    {
        memset(cntA,0,sizeof(cntA));
        memset(cntB,0,sizeof(cntB));
        cin>>a>>b;
        na=strlen(a);
        nb=strlen(b);
        for(int i=0;i<na;i++)
        {
            cntA[a[i]-'a']++;
        }
        for(int i=0;i<nb;i++)
        {
            cntB[b[i]-'a']++;
        }
        for(int i=0;i<M;i++)
        {
            if(abs(cntA[i]-cntB[i])&1)
            {
                ok=0;
                break;
            }
        }
        cout<<ok;
    }
    cout<<flush;
}