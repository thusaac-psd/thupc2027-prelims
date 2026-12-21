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
        b=1.5*fabs(X.x-Y.x);
        dt=fabs(v.x-u.x);
    }
    else{
        k=slope(u,r);
        b=fabs((Y.y-k*Y.x)-(X.y-k*X.x))*1.5;
        dt=fabs((v.y-k*v.x)-(u.y-k*u.x));       
    }
    long long div=(long long)(dt/b+0.5);
    return fabs(b*div-dt)<eps;
}
bool check(Node u,Node v,Node X,Node Y){
    Node nx=rev(X,u,Y);
    return chk(u,v,X,Y)&chk(u,v,nx,Y);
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