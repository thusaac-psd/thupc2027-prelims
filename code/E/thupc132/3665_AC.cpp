#include<bits/stdc++.h>
using namespace std;
int n;
bool an[100005];
int main()
{
    cin>>n;
    cout<<(n+1)/2<<'\n';
    for(int i=1;1+i<=n-i;i++)
        cout<<1+i<<' '<<n-i<<'\n';
    cout<<1<<' '<<n/2<<'\n';
    cout.flush();
    for(int i=1;i<=(n+1)/2;i++)
    {
        char x;
        cin>>x;
        an[i]=x-'0';
    }
    int ww=0;
    for(int i=1;i<(n+1)/2;i++)
        if(an[i])
            ww=i;
    if(an[(n+1)/2])
        cout<<1+ww;
    else
        cout<<n-ww;
    return 0;
}
