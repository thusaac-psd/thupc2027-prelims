#include<bits/stdc++.h>
using namespace std;
const long double eps=1e-6;
struct Node{
    long long x,y;
}a[4],b[4];
long long c[4],d[4];
Node rev(Node u,Node X,Node Y){
    return Node{X.x+Y.x-u.x,X.y+Y.y-u.y};
}
long double slope(Node u,Node v){
    return 1.0*(u.y-v.y)/(u.x-v.x);
}
long long dis(Node u,Node v){
    return 1ll*(u.x-v.x)*(u.x-v.x)+1ll*(u.y-v.y)*(u.y-v.y);
}
bool chk(Node u,Node v,Node X,Node Y){
    Node r=rev(u,X,Y);
    long double k,b,dt;
    if(u.x==r.x){
        return (2*abs(v.x-u.x)%(3*abs(X.x-Y.x))==0);
    }
    else{
        k=slope(u,r);
        b=fabs((1.0*Y.y-k*Y.x)-(1.0*X.y-k*X.x))*3;
        dt=fabs((1.0*v.y-k*v.x)-(1.0*u.y-k*u.x))*2;
    }
    long long div;
    if(dt/b>=0) div=(long long)(dt/b+0.5);
    else div=(long long)(dt/b-0.5);
    return fabs(1.0*b*div-dt)<eps;
}
bool check(Node u,Node v,Node X,Node Y){
    Node nx=rev(X,u,Y);
    Node ny=rev(Y,u,X);
    return chk(u,v,X,Y)&chk(u,v,nx,Y)&chk(u,v,X,ny);
}
int main(){
    int T; scanf("%d",&T);
    while(T--){
        for(int i=1;i<=3;i++) scanf("%lld%lld",&a[i].x,&a[i].y);
        for(int i=1;i<=3;i++) scanf("%lld%lld",&b[i].x,&b[i].y);
        
        bool ans=1;
        ans&=check(a[1],b[1],a[2],a[3]);
        ans&=check(a[2],b[2],a[1],a[3]);
        ans&=check(a[3],b[3],a[1],a[2]);
        c[1]=dis(a[1],a[2]); c[2]=dis(a[1],a[3]); c[3]=dis(a[2],a[3]);
        d[1]=dis(b[1],b[2]); d[2]=dis(b[1],b[3]); d[3]=dis(b[2],b[3]);
        sort(c+1,c+4); sort(d+1,d+4);
        for(int i=1;i<=3;i++) ans&=(c[i]==d[i]);
        if(ans) puts("Yes");
        else puts("No");
    }
    return 0;
}