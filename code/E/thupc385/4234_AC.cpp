#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin>>n;
    if(n==1)
    {
        cout<<0<<endl;
        cout<<1<<endl;
        return 0;
    }
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++)
    {
        cout<<min(i+1,n)<<" "<<min(i+m,n)<<endl;
    }
    string s;
    cin>>s;
    int l=-1,r=-1;
    for(int i=0;i<m;i++)
    {
        if(s[i]=='1')
        {
            if(l==-1) l=i;
            r=max(r,i); 
        }
    }
    int x;
    if(l==-1)
    {
        x=1;
    }
    else
    {
        if(l==0)
        {
            x=r+2;
        }
        else
        {
            x=l+m+1;
        }
    }
    cout<<x<<endl;
    return 0;
}