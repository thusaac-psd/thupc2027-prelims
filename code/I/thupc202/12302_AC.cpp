#include<bits/stdc++.h>
#define psb push_back
using namespace std;
typedef long long LL;
inline int read(){
    char ch=getchar();
    while(!isdigit(ch) && ch!='-') ch=getchar();
    int x=0,ff=1; if(ch=='-') ff=-1,ch=getchar();
    while(isdigit(ch)) x=(x<<3) + (x<<1) + (ch^48),ch=getchar();
    return x*ff;
}
const int N=2e6+5;
struct dt{
    LL x,y;
    dt operator +(dt A) const {return (dt){x+A.x,y+A.y};}
    dt operator -(dt A) const {return (dt){x-A.x,y-A.y};}
    dt operator *(LL k) const {return (dt){x*k,y*k};}
    bool operator ==(dt A) const {return x==A.x && y==A.y;}
};
#define ay3 array<dt,3>
ay3 p,q; bool rs=0;
void dfs(int d,ay3 p1){
    if(p1==q) rs=1;
    if(d==3 || rs) return ;
    for(int i=0;i<3;i++){
        ay3 p2=p1;
        if(i==0) p2[0]=p2[1]+p2[2]-p2[0];
        if(i==1) p2[1]=p2[0]+p2[2]-p2[1];
        if(i==2) p2[2]=p2[1]+p2[0]-p2[2];
        dfs(d+1,p2);
    }
}
void vmain(){
    for(int i=0;i<3;i++) p[i]={read(),read()};
    for(int i=0;i<3;i++) q[i]={read(),read()};
    dt b=p[1]-p[0],a=p[2]-p[0],c=p[1]-p[2];
    dt l1=b+c,l2=a+b,z=q[0]-p[0];
    LL fm=l1.x*l2.y-l1.y*l2.x;
    LL fzk1=z.x*l2.y-z.y*l2.x;
    LL fzk2=z.y*l1.x-z.x*l1.y;
    if(!(fzk1%fm==0 && fzk2%fm==0)) {puts("No"); return ;}
    fzk1/=fm; fzk2/=fm;
    for(int i=1;i<3;i++) p[i]=p[i]-p[0],q[i]=q[i]-q[0];
    p[0]=q[0]={0,0}; rs=0; dfs(0,p);
    if(rs) {puts("Yes"); return ;}
    else puts("No");
}
int main(){
    int T=read(); while(T--) vmain();
    return 0;
}
/*
g++ d.cpp -o d -Wl,--stack=999999999 -Wall -O2 -std=c++17
.\d.exe <1.in > 1.out
*
*/