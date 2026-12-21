#include<bits/stdc++.h>

using namespace std;
using ll=long long;

void Solve()
{
    ll a1,a2,b1,b2,c1,c2;
    ll A1,A2,B1,B2,C1,C2;
    cin>>a1>>a2>>b1>>b2>>c1>>c2;
    cin>>A1>>A2>>B1>>B2>>C1>>C2;
    ll dx1=b1-a1,dx2=b2-a2;
    ll dy1=c1-a1,dy2=c2-a2;

    auto calc=[&](ll D1,ll D2)->array<ll,3>
    {
        ll tmp=dx1*dy2-dx2*dy1;
        if(tmp==0) return {-1,-1,-1};
        ll dx=(D1*dy2-D2*dy1);
        ll dy=(dx1*D2-dx2*D1);
        if(dx%tmp) return {-1,-1,-1};
        if(dy%tmp) return {-1,-1,-1};
        return {0,dx/tmp,dy/tmp};
    };
    auto [_,X1,X2]=calc(A1-a1,A2-a2);
    auto [__,Y1,Y2]=calc(B1-a1,B2-a2);
    auto [___,Z1,Z2]=calc(C1-a1,C2-a2);
    if(_==-1 || __==-1 || ___==-1)
    {
        cout<<"NO\n";return;
    }
    if((X1-X2)%3 || (Y1-Y2-1)%3 || (Z1-Z2-2)%3)
    {
        cout<<"NO\n";return;
    }
    if(abs(X1-Y1)+abs(X2-Y2)==1 && abs(X1-Z1)+abs(X2-Z2)==1 && abs(Y1-Z1)==1 && abs(Y2-Z2)==1)
    {
        cout<<"YES\n";return;
    }
    if(abs(Y1-X1)+abs(Y2-X2)==1 && abs(Y1-Z1)+abs(Y2-Z2)==1 && abs(X1-Z1)==1 && abs(X2-Z2)==1)
    {
        cout<<"YES\n";return;
    }
    if(abs(Z1-X1)+abs(Z2-X2)==1 && abs(Z1-Y1)+abs(Z2-Y2)==1 && abs(X1-Y1)==1 && abs(X2-Y2)==1)
    {
        cout<<"YES\n";return;
    }
    cout<<"NO\n";
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t=1;
    cin>>t;
    while(t--) Solve();
    return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

*/