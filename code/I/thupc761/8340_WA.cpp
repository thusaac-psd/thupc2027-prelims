#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <map>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
double f[11][11];
ll x[4],y[4],u[4],v[4];
ll dist1(int i,int j){
    return (x[i]-x[j])*(x[i]-x[j])+(y[i]-y[j])*(y[i]-y[j]);
}
ll dist2(int i,int j){
    return (u[i]-u[j])*(u[i]-u[j])+(v[i]-v[j])*(v[i]-v[j]);
}
ll read(){
    ll x=0,w=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')w=-1;c=getchar();}
    while('0'<=c&&c<='9'){x=(x<<3)+(x<<1)+c-'0',c=getchar();}
    return x*w;
}
bool check(){
    ll vx1=x[2]-x[1],vy1=y[2]-y[1],vx2=x[3]-x[1],vy2=y[3]-y[1];
    ll ux1=u[2]-u[1],uy1=v[2]-v[1],ux2=u[3]-u[1],uy2=v[3]-v[1];
    ll dx=u[1]-x[1],dy=v[1]-y[1];
    ll den=vx1*vy2-vx2*vy1;
    ll pa=dx*vy2-dy*vx2,pb=vx1*dy-vy1*dx;
    if(pa%den!=0||pb%den!=0)return 0;
    ll a=pa/den,b=pb/den;
    if((a-b)%3==0)return 1;
    else return 0;
}
void solve(){
    for(int i=1;i<=3;i++)x[i]=read(),y[i]=read();
    for(int i=1;i<=3;i++)u[i]=read(),v[i]=read();
    if(dist1(1,2)!=dist2(1,2)){puts("No");return;}
    if(dist1(1,3)!=dist2(1,3)){puts("No");return;}
    if(dist1(2,3)!=dist2(2,3)){puts("No");return;}
    bool flag=1;
    for(int i=1;i<=3;i++){
        swap(x[i],x[1]);swap(y[i],y[1]);
        swap(u[i],u[1]);swap(v[i],v[1]);
        if(!check())flag=0;
    }
    if(flag)puts("Yes");
    else puts("No");
}
int main(){
    int T=read();
    while(T--){
        solve();
    }
    return 0;
}