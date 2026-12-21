#include<bits/stdc++.h>
using namespace std;
int aa[27],bb[27];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int _;
    cin>>_;
    while(_--)
    {
        string a,b;
        cin>>a>>b;
        memset(aa,0,sizeof(aa));
        memset(bb,0,sizeof(bb));
        for(auto x:a)
        {
            aa[x-'a']++;
        }
        for(auto x:b)
        {
            bb[x-'a']++;
        }
        bool tg=1;
        for(int i=0;i<26;i++)
        {
            if((aa[i]%2)!=(bb[i]%2))tg=0;
        }
        if(tg)
        {
            cout<<1;
        }
        else cout<<0;
    }
}