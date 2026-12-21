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
ay3 p,q; dt d1,d2; LL dx,dy,px,py,qx,qy; bool rs;
bool chk(ay3 A,ay3 B){
    // for(int i=0;i<3;i++) {
    //     cout<<A[i].x<<" "<<A[i].y<<" ";
    // }
    // cout<<"\n";
    // for(int i=0;i<3;i++) {
    //     cout<<B[i].x<<" "<<B[i].y<<" ";
    // }
    // cout<<"\n";
    for(int i=0;i<3;i++) A[i]=A[i]-B[i];
    if(!(A[0]==A[1]) || !(A[0]==A[2])) return 0;
    dt z=A[0];
    int px = d1.x, py = d1.y;
    int qx = d2.x, qy = d2.y;
    int ax = z.x, ay = z.y;
    int k_ = -114514, k = -114514;
    // cout << "we want to solve : k(" << d1.x << ", " << d1.y << ") + k_ (" << d2.x << ", " << d2.y << ") = " << "(" << z.x << ", " << z.y << ") : \n";
    if(d1.x==0){
        if(ax % qx == 0){
            k_ = ax / qx;
            if((ay - k_ * qy) % py){
                k = (ay - k_ * qy) / py; /*cout << "k is " << k << " and k_ is " << k_ << "\n";*/return 1;}
            else return 0;
        } else return 0;
    }
    if(d1.y == 0){
        if(ay % qy == 0){
            k_ = ay / qy;
            if((ax - k_ * qx) % px){
                k = (ax - k_ * qx) / px; /*cout << "k is " << k << " and k_ is " << k_ << "\n";*/return 1;}
            else return 0;
        } else return 0;
    }
    if(d2.x==0){
        if(ax % px == 0){
            k_ = ax / px;
            if((ay - k_ * py) % qy){
                k = (ay - k_ * py) / qy; /*cout << "k is " << k << " and k_ is " << k_ << "\n";*/return 1;}
            else return 0;
        } else return 0;
    }
    if(d2.y == 0){
        if(ay % py == 0){
            k_ = ay / py;
            if((ax - k_ * px) % qx){
                k = (ax - k_ * px) / qx; /*cout << "k is " << k << " and k_ is " << k_ << "\n";*/return 1;}
            else return 0;
        } else return 0;
    }
    int ap = ay * px - ax * py;
    int qp = qy * px - qx * py;
    if(qp == 0){
        if(ap == 0) return 1;
        else return 0;
    }
    if(ap % qp == 0){
        k_ = ap / qp;
    } else return 0;
    int aq = ay * qx - ax * qy;
    int pq = py * qx - px * qy;
    if(pq == 0){
        if(aq == 0) return 1;
        else return 0;
    }
    if(aq % pq == 0){
        k = aq / pq;
    } else return 0;
    if(k != -114514 && k_ != -114514){
        // cout << "k is " << k << " and k_ is " << k_ << "\n";
        return 1;
    }
    return 0;
}
void dfs(int d,ay3 p1){
    rs|=chk(p1,q);
    if(d==3 || rs) return ;
    for(int i=0;i<3;i++){
        ay3 p2=p1;
        if(i==0) p2[0]=p2[1]+p2[2]-p2[0];
        if(i==1) p2[1]=p2[0]+p2[2]-p2[1];
        if(i==2) p2[2]=p2[1]+p2[0]-p2[2];
        dfs(d+1,p2);
    }
}
void vmain(){ rs=0;
    for(int i=0;i<3;i++) p[i]={read(),read()};
    for(int i=0;i<3;i++) q[i]={read(),read()};
    d1=p[1]+p[2]-(p[0]*2);
    d2=p[0]+p[1]-(p[2]*2);
    dfs(0,p);
    puts(rs?"Yes":"No"); 
}
int main(){
    int T=read(); while(T--) vmain();
    return 0;
}
/*
g++ c.cpp -o c -Wl,--stack=999999999 -Wall -O2 -std=c++17
.\c.exe <2.in > 2.out
*
*/