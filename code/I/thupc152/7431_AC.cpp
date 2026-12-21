#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<int,int> PII;
const int N=100005;
inline LL read(){
    LL res=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        res=(res<<3)+(res<<1)+ch-'0';
        ch=getchar();
    }
    return res*f;
}
struct point{
    LL x,y;
    bool operator<(const point P)const{
        if(x!=P.x) return x<P.x;
        return y<P.y;
    }
}p[4],q[4];
LL dx(point x,point y){ return x.x-y.x; }
LL dy(point x,point y){ return x.y-y.y; }
struct val{
    LL x,y;
};
bool check(__int128 a,__int128 b,__int128 c,__int128 d,__int128 e,__int128 f){
    //printf("%lld %lld %lld %lld %lld %lld\n",a,b,c,d,e,f);
    if(a==0){
        if(c%b!=0) return false;
        else{
            __int128 y=c/b;
            __int128 v1=f-e*y;
            if(d==0) return v1==0;
            else return v1%d==0;
        }
    }
    if(b*d==a*e){
        if(a*f==c*d){
            if(b%a==0){
                if(c%a!=0) return false;
                else return true;
            }else return true;
        }else return false;
    }
    __int128 v1=-c*d+a*f,u1=-b*d+a*e;
    if(v1%u1!=0) return false;
    else{
        __int128 y=v1/u1;
        __int128 v2=c-b*y;
        if(v2%a==0) return true;
        else return false;
    }
}
void ch1(){ p[1].x=(p[2].x+p[3].x-p[1].x);p[1].y=(p[2].y+p[3].y-p[1].y);}
void ch2(){ p[2].x=(p[1].x+p[3].x-p[2].x);p[2].y=(p[1].y+p[3].y-p[2].y);}
void ch3(){ p[3].x=(p[1].x+p[2].x-p[3].x);p[3].y=(p[1].y+p[2].y-p[3].y); }
void solve(){
    for(int i=1;i<=3;i++) p[i].x=read(),p[i].y=read();
    for(int i=1;i<=3;i++) q[i].x=read(),q[i].y=read();
    if(dx(p[2],p[1])==dx(q[2],q[1])&&dx(p[3],p[2])==dx(q[3],q[2])
    &&dy(p[2],p[1])==dy(q[2],q[1])&&dy(p[3],p[2])==dy(q[3],q[2])){
        val v1={3*dx(p[2],p[1]),3*dy(p[2],p[1])};
        val v2={p[2].x+p[3].x-p[1].x*2,p[2].y+p[3].y-p[1].y*2};
        if(check(v1.x,v2.x,dx(q[1],p[1]),v1.y,v2.y,dy(q[1],p[1]))) puts("Yes");
        else puts("No");
        return;
    }
    ch1();
    if(dx(p[2],p[1])==dx(q[2],q[1])&&dx(p[3],p[2])==dx(q[3],q[2])
    &&dy(p[2],p[1])==dy(q[2],q[1])&&dy(p[3],p[2])==dy(q[3],q[2])){
        val v1={3*dx(p[2],p[1]),3*dy(p[2],p[1])};
        val v2={p[2].x+p[3].x-p[1].x*2,p[2].y+p[3].y-p[1].y*2};
        if(check(v1.x,v2.x,dx(q[1],p[1]),v1.y,v2.y,dy(q[1],p[1]))) puts("Yes");
        else puts("No");
        return;
    }
    ch1();ch2();
    if(dx(p[2],p[1])==dx(q[2],q[1])&&dx(p[3],p[2])==dx(q[3],q[2])
    &&dy(p[2],p[1])==dy(q[2],q[1])&&dy(p[3],p[2])==dy(q[3],q[2])){
        val v1={3*dx(p[2],p[1]),3*dy(p[2],p[1])};
        val v2={p[2].x+p[3].x-p[1].x*2,p[2].y+p[3].y-p[1].y*2};
        if(check(v1.x,v2.x,dx(q[1],p[1]),v1.y,v2.y,dy(q[1],p[1]))) puts("Yes");
        else puts("No");
        return;
    }
    ch2();ch3();
    if(dx(p[2],p[1])==dx(q[2],q[1])&&dx(p[3],p[2])==dx(q[3],q[2])
    &&dy(p[2],p[1])==dy(q[2],q[1])&&dy(p[3],p[2])==dy(q[3],q[2])){
        val v1={3*dx(p[2],p[1]),3*dy(p[2],p[1])};
        val v2={p[2].x+p[3].x-p[1].x*2,p[2].y+p[3].y-p[1].y*2};
        if(check(v1.x,v2.x,dx(q[1],p[1]),v1.y,v2.y,dy(q[1],p[1]))) puts("Yes");
        else puts("No");
        return;
    }
    ch3();ch2();ch3();
    if(dx(p[2],p[1])==dx(q[2],q[1])&&dx(p[3],p[2])==dx(q[3],q[2])
    &&dy(p[2],p[1])==dy(q[2],q[1])&&dy(p[3],p[2])==dy(q[3],q[2])){
        val v1={3*dx(p[2],p[1]),3*dy(p[2],p[1])};
        val v2={p[2].x+p[3].x-p[1].x*2,p[2].y+p[3].y-p[1].y*2};
        if(check(v1.x,v2.x,dx(q[1],p[1]),v1.y,v2.y,dy(q[1],p[1]))) puts("Yes");
        else puts("No");
        return;
    }
    ch3();ch1();
    if(dx(p[2],p[1])==dx(q[2],q[1])&&dx(p[3],p[2])==dx(q[3],q[2])
    &&dy(p[2],p[1])==dy(q[2],q[1])&&dy(p[3],p[2])==dy(q[3],q[2])){
        val v1={3*dx(p[2],p[1]),3*dy(p[2],p[1])};
        val v2={p[2].x+p[3].x-p[1].x*2,p[2].y+p[3].y-p[1].y*2};
        if(check(v1.x,v2.x,dx(q[1],p[1]),v1.y,v2.y,dy(q[1],p[1]))) puts("Yes");
        else puts("No");
        return;
    }
    puts("No");
}
int main(){
    int T=read();
    while(T--) solve();
    return 0;
}
/*
1
0 0 1 0 0 1
1 0 2 0 1 1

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