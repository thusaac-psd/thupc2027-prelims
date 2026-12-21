#include<bits/stdc++.h>
#define int __int128
using namespace std;
bool solve(int x1,int y1,int x2,int y2,int x3,int y3,int u1,int v1,int u2,int v2,int u3,int v3){
    if (u1-x1!=u2-x2||u2-x2!=u3-x3||v1-y1!=v2-y2||v2-y2!=v3-y3) return 0;
    int a=x2-x1,b=y2-y1,c=x3-x2,d=y3-y2,dt1=u1-x1,dt2=v1-y1;
    if (b*c==a*d) return (b*dt1-a*dt2==0&&d*dt1-c*dt2==0);
    if (!((b*dt1-a*dt2)%(b*c-a*d)==0&&(d*dt1-c*dt2)%(a*d-b*c)==0)) return 0;
    int x=(b*dt1-a*dt2)/(b*c-a*d),y=(d*dt1-c*dt2)/(a*d-b*c);
    return ((x+y)%3==0);
}
signed main(){
    signed T;
    cin>>T;
    while (T--){
        signed x1,x2,y1,y2,z1,z2,u1,u2,v1,v2,w1,w2;
        cin>>x1>>x2>>y1>>y2>>z1>>z2>>u1>>u2>>v1>>v2>>w1>>w2;
        bool ans=0;
        ans|=solve(x1,x2,y1,y2,z1,z2,u1,u2,v1,v2,w1,w2);
        x1=y1+z1-x1,x2=y2+z2-x2;
        ans|=solve(x1,x2,y1,y2,z1,z2,u1,u2,v1,v2,w1,w2);
        if (ans) cout<<"Yes\n";
        else cout<<"No\n";
    }
}
