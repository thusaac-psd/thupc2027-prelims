#include<bits/stdc++.h>
using namespace std;
int main()
{
    int t;
    string a,b;
    cin>>t;
    int ca[30]={},cb[30]={};
    while(t--)
    {
        cin>>a>>b;
        for(int i=0;i<a.length();i++)
        {
            ca[a[i]-'a'+1]++;
        }
        for(int i=0;i<b.length();i++)
        {
            cb[b[i]-'a'+1]++;
        }
        bool flag=1;
        for(int i=1;i<=26;i++)
        {
            if((cb[i]-ca[i])%2!=0)
            {
                flag=0;
                break;
            }
        }
        if(flag)cout<<1;
        else cout<<0;
        for(int i=1;i<=26;i++)
        {
            ca[i]=0;
            cb[i]=0;
        }
    }
}