#include<bits/stdc++.h>
using namespace std;

int n,m;
string S;
int main()
{
    cin>>n;m=(n+1)/2;
    cout<<(n+1)/2<<endl;
    if(n%2==0)
    {
        for(int i=1,j=n/2;i<=n/2;i++,j++)cout<<i<<" "<<j<<endl;
        cin>>S;S=" "+S;
        for(int i=1;i<n/2;i++)if(S[i]=='1'&&S[i+1]!='1'){cout<<i<<endl;return 0;}
        for(int i=n/2;i+1<n;i++)if(S[i-n/2+1]=='0'&&S[i-n/2+2]=='1'){cout<<i+1<<endl;return 0;}
        if(count(S.begin(),S.end(),'1')==n/2)cout<<n/2<<endl;
        else cout<<n<<endl;
        return 0;
    }
    for(int i=1,j=m;j<=n;i++,j++)cout<<i<<" "<<j<<endl;
    cin>>S;S=" "+S;
    for(int i=1;i<m;i++)if(S[i]=='1'&&S[i+1]!='1'){cout<<i<<endl;return 0;}
    for(int i=m;i<n;i++)if(S[i-m+1]=='0'&&S[i-m+2]=='1'){cout<<i+1<<endl;return 0;}
    cout<<m<<endl;
}