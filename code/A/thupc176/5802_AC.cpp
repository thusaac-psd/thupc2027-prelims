#include<bits/stdc++.h>
#define N 214514
using namespace std;
int T;
string a,b;
int sz[27];
void solve()
{
    for(int i=0;i<=26;i++) sz[i]=0;
    cin>>a>>b;
    for(auto s:a)
        sz[s-'a']++;
    for(auto s:b)
        sz[s-'a']--;
    for(int i=0;i<=26;i++){
        if(abs(sz[i])%2==1) {cout<<0;return;}
    }cout<<1;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--)
    {
        solve();
    }

}