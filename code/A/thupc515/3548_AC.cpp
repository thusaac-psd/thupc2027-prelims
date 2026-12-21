#include<stdio.h>
#include<iostream>
#include<algorithm>
#include<vector>
#define int long long
using namespace std;
int T,n,t[30];string s;
inline void work()
{
    for(int i=0;i<26;++i) t[i]=0;
    for(int O:{0,1})
        {cin>>s;for(char c:s) t[c-'a']^=1;}
    for(int i=0;i<26;++i)
        if(t[i]){cout<<0;return ;}
    cout<<1;return ;
}
signed main()
{
    cin.tie(0),cout.tie(0);
    ios::sync_with_stdio(0);
    cin>>T;while(T--) work();
}