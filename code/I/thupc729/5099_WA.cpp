#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#define int long long

struct P{
    int x,y;
    P(int xx=0,int yy=0){x=xx,y=yy;}
    friend P operator +(P A,P B){A.x+=B.x,A.y+=B.y; return A;}
    friend P operator -(P A,P B){A.x-=B.x,A.y-=B.y; return A;}
    friend int operator *(P A,P B){return A.x*B.x+A.y*B.y;}
    friend int operator ^(P A,P B){return A.x*B.y-A.y*B.x;}
}p[3],q[3];

int T;

signed main(){
    ios::sync_with_stdio(0),cin.tie(0);

    cin>>T;

    while (T--){
        int ok=1;

        for (int i=0;i<3;++i) cin>>p[i].x>>p[i].y;
        for (int i=0;i<3;++i) cin>>q[i].x>>q[i].y;
        for (int i=1;i<3;++i) p[i]=p[i]-p[0];
        for (int i=0;i<3;++i) q[i]=q[i]-p[0];
        
        P u=p[1]-p[0],v=p[2]-p[0];
        int A=u.x,B=v.x,C=u.y,D=v.y;
        int del=(A*D-B*C);

        for (int i=0;i<3;++i){
            int X=q[i].x*D+q[i].y*(-B);
            int Y=q[i].x*(-C)+q[i].y*A;
            if (X%del!=0 || Y%del!=0) ok=0;
            X/=del,Y/=del;
            q[i]=P(X,Y);
        }

        // cout<<ok<<'\n';
        // for (int i=0;i<3;++i) cout<<q[i].x<<','<<q[i].y<<'\n';
        // cout<<'\n';

        int mx=9e18,my=9e18;
        for (int i=0;i<3;++i) mx=min(mx,q[i].x),my=min(my,q[i].y);
        for (int i=0;i<3;++i) if (q[i].x>mx+1 || q[i].y>my+1) ok=0;
        for (int i=0;i<3;++i) if (((q[i].x-q[i].y)%3+3)%3!=i) ok=0;

        cout<<(ok?"Yes\n":"No\n");
    }

    return 0;
}