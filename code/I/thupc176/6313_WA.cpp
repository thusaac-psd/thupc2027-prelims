#include<bits/stdc++.h>
#define N 214514
#define int long long
using namespace std;
int T;
int x[4],y[4];
int xx[4],yy[4];
int gcd;
int del[4],dell[4];
void solve()
{
    for(int i=1;i<=3;i++){cin>>x[i]>>y[i];  del[i]=y[i]-x[i];}
    for(int i=1;i<=3;i++) {cin>>xx[i]>>yy[i];dell[i]=yy[i]-xx[i];}
    int flag=1;
    if(__gcd(__gcd(x[1],x[2]),x[3])!=__gcd(__gcd(xx[1],xx[2]),xx[3])) flag=0;
    if(__gcd(__gcd(y[1],y[2]),y[3])!=__gcd(__gcd(yy[1],yy[2]),yy[3])) flag=0;
    if(__gcd(__gcd(del[1],del[2]),del[3])!=__gcd(__gcd(dell[1],dell[2]),dell[3])) flag=0;
    if(flag) cout<<"Yes\n";
    else cout<<"No\n";
    
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    //cout<<__gcd(5,0);
    while(T--)
    {
        solve();
    }

}