#include<bits/stdc++.h>
using namespace std;
const int S=26;
int c[2][S];
void solution()
{
    string s,t;
    cin>>s>>t;
    for(auto ch:s) c[0][ch-'a']++;
    for(auto ch:t) c[1][ch-'a']++;
    bool flag=1;
    for(int i=0;i<S;i++) flag&=(!((c[0][i]&1)^(c[1][i]&1)));
    cout<<flag;
    for(int i=0;i<S;i++) c[0][i]=c[1][i]=0;
}
int main()
{
    int t;
    cin>>t;
    while(t--)
        solution();
    return 0;
}