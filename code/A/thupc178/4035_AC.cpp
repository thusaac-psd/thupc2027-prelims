#include<bits/stdc++.h>
#pragma GCC optimize(2)
#pragma GCC optimize(3)
#pragma GCC optimize("Ofast")
using namespace std;
string s,t;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int T{};cin>>T;
    while(T--)
    {
        int a[26]{},b[26]{};
        cin>>s>>t;
        for(char i:s)a[i-'a']++;
        for(char i:t)b[i-'a']++;
        for(int i=0;i<26;i++)
            if(a[i]%2!=b[i]%2)
                {cout<<0;goto exit;}
        cout<<1;
        exit:;
    }
    return 0;
}