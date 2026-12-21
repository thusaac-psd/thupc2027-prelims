#include<bits/stdc++.h>
using namespace std;

const int N=1e6+10;
char A[N],B[N];

int a[30],b[30];

void sol()
{
    memset(a,0,sizeof a);
    memset(b,0,sizeof b);
    cin>>A>>B;

    for(int i=0,_A=strlen(A);i<_A;++i)
        ++a[A[i]-'a'];
    for(int i=0,_B=strlen(B);i<_B;++i)
        ++b[B[i]-'a'];
    
    bool f=1;

    for(int i=0;i<26;++i)
        if((a[i]-b[i])&1)f=0;

    cout<<f;
}

signed main()
{

    // freopen("1.in","r",stdin);
    // freopen("1.out","w",stdout);

    int T;cin>>T;
    while(T--)
        sol();

    return 0;
}