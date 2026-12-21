#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,m;
    cin>>n;
    m=(n+1)/2;
    cout<<m<<endl;
    for(int j=1;j<=m;j++)
        cout<<j<<' '<<min(n,j+m-1)<<endl;
    cout.flush();
    string a;
    cin>>a;
    int p,c=0;
    if(a[0]=='1')
    {
        while(c<m&&a[c]=='1') c++;
        p=c;
    }
    else
    {
        while(c<m&&a[c]=='0') c++;
        p=m+c;
    }
    cout<<p<<endl;
    cout.flush();
}