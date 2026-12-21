#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fstrict-aliasing")
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define File(x) (freopen(x".in","r",stdin),freopen(x".out","w",stdout))
const int mod=998244353;
inline int read(){int x=0,f=1;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();return x*f;}
int qpow(int a,int b){int s=1;for(;b;b>>=1,a=a*a%mod)if(b&1)s=s*a%mod;return s;}
int cr(int ax,int ay,int bx,int by){return ax*by-ay*bx;}
int dis2(int x1,int y1,int x2,int y2){int dx=x1-x2,dy=y1-y2;return dx*dx+dy*dy;}
void work(){
    int x[3],y[3],u[3],v[3];
    for(int i=0;i<3;i++)x[i]=read(),y[i]=read();
    for(int i=0;i<3;i++)u[i]=read(),v[i]=read();
    int D=cr(x[1]-x[0],y[1]-y[0],x[2]-x[0],y[2]-y[0]);
    if(!D)return puts("No"),void();
    int w[3][3];
    for(int i=0;i<3;i++){
        int ax=u[i]-x[0],ay=v[i]-y[0];
        int b=cr(ax,ay,x[2]-x[0],y[2]-y[0]);
        int c=cr(x[1]-x[0],y[1]-y[0],ax,ay);
        if(b%D||c%D)return puts("No"),void();
        w[i][1]=b/D,w[i][2]=c/D;
        w[i][0]=1-w[i][1]-w[i][2];
    }
    int a[3]={
        dis2(x[0],y[0],x[1],y[1]),
        dis2(x[0],y[0],x[2],y[2]),
        dis2(x[1],y[1],x[2],y[2])
    };
    int b[3]={
        dis2(u[0],v[0],u[1],v[1]),
        dis2(u[0],v[0],u[2],v[2]),
        dis2(u[1],v[1],u[2],v[2])
    };
    sort(a,a+3),sort(b,b+3);
    for(int i=0;i<3;i++)if(a[i]!=b[i])return puts("No"),void();
    for(int i=0;i<3;i++){
        int z=w[i][0]-(i==0);
        if((w[i][1]-(i==1)-z)%3||(w[i][2]-(i==2)-z)%3)return puts("No"),void();
    }
    puts("Yes");
}
void clear(){}
signed main(){
    int _=read();
    while(_--)work(),clear();
    return 0;
}
