#include<bits/stdc++.h>
#pragma GCC optimize(2)
#pragma GCC optimize(3)
#pragma GCC optimize("Ofast")
using namespace std;
const int MAXN=100005;
int n,m,t[MAXN],c[MAXN];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>n,m=(n+1)/2;
    cout<<m<<'\n';
    for(int i=1;i<=m;i++)cout<<i<<" "<<i+m-1<<'\n';
    cout<<flush;
    int cnt{};
    for(int i=1;i<=m;i++)
    {
        char ch{};cin>>ch;
        if(ch=='1')t[i]++,t[i+m]--,cnt++;
        c[i]++,c[i+m]--;
    }
    for(int i=1;i<=n;i++)
    {
        t[i]+=t[i-1],c[i]+=c[i-1];
        if(t[i]==c[i]&&c[i]==cnt)cout<<i,exit(0);
    }
    return 0;
}