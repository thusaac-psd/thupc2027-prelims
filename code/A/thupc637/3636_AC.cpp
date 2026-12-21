#include<bits/stdc++.h>
using namespace std;
void run()
{
    string a,b;
    cin>>a>>b;
    int vis0=0,vis1=0;
    for(char c:a) vis0^=1<<c-'a';
    for(char c:b) vis1^=1<<c-'a';
    if(vis0!=vis1) cout<<0;
    else cout<<1;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>t;
    while(t--) run();
    return 0;
}