#include<bits/stdc++.h>
using namespace std;
template <typename T>
inline void read(T &x){
    x=0;
    int f=1;	
    char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    x*=f;
    return ;
}
template <typename T>
inline void write(T x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) write(x/10);
    putchar(x%10+'0');
    return ;
}
bool Mbe;
#define fi first
#define se second
#define chkmin(x,y) (x=min(x,y))
#define chkmax(x,y) (x=max(x,y))
typedef long long ll;
typedef unsigned long long ull;		 
typedef __int128 i128;
typedef pair<int,int> PII; 
typedef pair<ll,int> PLI;
const int N=2e3+5;
struct Point{
    ll x,y;
    Point(){}
    Point(ll _x,ll _y):x(_x),y(_y){}
    inline Point operator + (const Point& b)const{
        return Point(x+b.x,y+b.y);
    }
    inline Point operator - (const Point& b)const{
        return Point(x-b.x,y-b.y);
    }
    inline Point operator * (const int& z)const{
        return Point(x*z,y*z);
    }
    inline bool operator < (const Point& b)const{
        return x<b.x||x==b.x&&y<b.y;
    }
    inline bool operator == (const Point& b)const{
        return x==b.x&&y==b.y;
    }
};
inline ll det(Point A,Point B){
    return A.x*B.y-A.y*B.x;
}
#define inv(p) Point(-(p).x,-(p).y)
#define tr(A,B,C) (B+C-A)
Point P[N],Q[N],Rp[N],Rq[N],Gp,Gq;
inline bool attempt(Point A,Point B,Point C,Point D){
    Point vec1=tr(A,B,tr(C,A,B))-A,vec2=tr(A,C,tr(B,A,C))-A,s=D-A;
    if(!s.x&&!s.y) return true;
    ll d=det(vec1,vec2);
    if(!d) return false;
    ll n=det(s,vec2),m=det(s,vec1);
    if(n%d||m%d) return false;
    return true;
}
void solve(){
    for(int i=0;i<3;++i) read(P[i].x),read(P[i].y);
    for(int i=0;i<3;++i) read(Q[i].x),read(Q[i].y);
    if(!det(Q[1]-Q[0],Q[2]-Q[0])) return (void)(puts("No"));
    bool s1=false,s2=false;
    Gp=P[0]+P[1]+P[2],Gq=Q[0]+Q[1]+Q[2];
    for(int i=0;i<3;++i) Rp[i]=P[i]*3-Gp;
    for(int i=0;i<3;++i) Rq[i]=Q[i]*3-Gq;
    sort(Rp,Rp+3),sort(Rq,Rq+3);
    do{
        bool same=true;
        for(int i=0;i<3;++i) same&=(Rp[i]==Rq[i]);
        s1|=same;
    }while(next_permutation(Rp,Rp+3));
    P[0]=P[1]+P[2]-P[0];
    Gp=P[0]+P[1]+P[2],Gq=Q[0]+Q[1]+Q[2];
    for(int i=0;i<3;++i) Rp[i]=P[i]*3-Gp;
    for(int i=0;i<3;++i) Rq[i]=Q[i]*3-Gq;
    sort(Rp,Rp+3),sort(Rq,Rq+3);
    do{
        bool same=true;
        for(int i=0;i<3;++i) same&=(Rp[i]==Rq[i]);
        s1|=same;
    }while(next_permutation(Rp,Rp+3));
    if(!s1&&!s2) return (void)(puts("No"));
    if(!attempt(P[0],P[1],P[2],Q[0])) return (void)(puts("No"));
    if(!attempt(P[1],P[0],P[2],Q[1])) return (void)(puts("No"));
    if(!attempt(P[2],P[0],P[1],Q[2])) return (void)(puts("No"));
    puts("Yes");
}   
bool Med;
int main(){
    int c=1,T=1;
    read(T);
    while(T--) solve();
    return 0;
}