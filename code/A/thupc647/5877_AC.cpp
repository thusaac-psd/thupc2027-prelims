#include <bits/stdc++.h>
using namespace std;
int a[30],b[30];
void solve()
{
    memset(a,0,sizeof(a));
    memset(b,0,sizeof(b));
    string s,t;
    cin>>s>>t;
    for(char c:s)a[c-'a']^=1;
    for(char c:t)b[c-'a']^=1;
    bool ans=1;
    for(int i=0;i<26;++i)
    {
        if(a[i]!=b[i])ans=0;
    }
    if(ans)cout<<1;
    else cout<<0;
}
int main() {
    // Your code here
    int T;
    cin>>T;
    while(T--)solve();
    return 0;
}
