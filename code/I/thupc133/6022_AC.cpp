#include<bits/stdc++.h>
using namespace std;

typedef __int128 ll;
const int N=1e6+3;
array<ll,2>S[3],T[3];
bool OK()
{
    ll C0=T[0][0]-S[0][0],C1=T[0][1]-S[0][1];
    ll px=S[1][0]+S[2][0]-2*S[0][0],py=S[1][1]+S[2][1]-2*S[0][1];
    ll wx=S[2][0]+S[0][0]-S[1][0],wy=S[2][1]+S[0][1]-S[1][1];
    ll qx=S[2][0]+wx-2*S[0][0],qy=S[2][1]+wy-2*S[0][1];
    ll y=C0*py-C1*px,x=qx*py-qy*px;
    if(y%x!=0)return 0;
    __int128 B=y/x,A=0;
    if(px)
    {
        ll v=C0-B*qx;
        if(v%px!=0)return 0;
        A=v/px;
    }
    else
    {
        ll v=C1-B*qy;
        if(v%py!=0)return 0;
        A=v/py;
    }
    array<__int128,2>P[3];
    for(int o:{0,1,2})P[o][0]=S[o][0]+A*px+B*qx,P[o][1]=S[o][1]+A*py+B*qy;
    for(int o:{0,1,2})if(P[o][0]!=T[o][0]||P[o][1]!=T[o][1])return 0;
    return 1;
}
ll read()
{
    int x;cin>>x;return x;
}
void Solve()
{
    for(int o:{0,1,2})S[o][0]=read(),S[o][1]=read();
    for(int o:{0,1,2})T[o][0]=read(),T[o][1]=read();
    if(OK()){cout<<"Yes\n";return;}
    for(int _=1;_<=12;_++)
    {
        if(_%2==1)
            for(int i:{0,1})S[0][i]=S[1][i]+S[2][i]-S[0][i];
        else
            for(int i:{0,1})S[1][i]=S[0][i]+S[2][i]-S[1][i];
        if(OK()){cout<<"Yes\n";return;}
    }
    cout<<"No\n";
}
int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int _=read();
    while(_--)Solve();
    return 0;
}