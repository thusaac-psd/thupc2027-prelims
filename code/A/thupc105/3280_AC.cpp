#include<bits/stdc++.h>
using namespace std;

int T,cnt[27];
string s,t;

int main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>T;
    while(T--)
    {
        cin>>s>>t;
        for(int i=0;i<26;i++)
            cnt[i]=0;
        for(char c:s)
            cnt[c-'a']^=1;
        for(char c:t)
            cnt[c-'a']^=1;
        int flag=0;
        for(int i=0;i<26;i++)
            flag|=cnt[i];
        cout<<(flag?0:1);
    }
    cout<<"\n";
}