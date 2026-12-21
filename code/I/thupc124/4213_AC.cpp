#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i128 __int128_t
struct Point2D{
    i128 x,y;
    friend Point2D operator+(Point2D s,Point2D t){
        return {s.x+t.x,s.y+t.y};
    }
    friend Point2D operator-(Point2D s,Point2D t){
        return {s.x-t.x,s.y-t.y};
    }
    friend bool operator==(Point2D s,Point2D t){
        return s.x==t.x&&s.y==t.y;
    }
    friend bool operator!=(Point2D s,Point2D t){
        return s.x!=t.x||s.y!=t.y;
    }
}p[4],q[4];
i128 cross(Point2D s,Point2D t){
    return s.x*t.y-s.y*t.x;
}
bool intersect(Point2D s,Point2D u,Point2D t,Point2D v){
    // s+au=t+bv
    // au-bv=t-s
    // a(u.x)-b(v.x)=o.x
    // a(u.y)-b(v.y)=o.y
    // a(u.x)(v.y)-b(v.x)(v.y)=o.x(v.y)
    // a(u.y)(v.x)-b(v.y)(v.x)=o.y(v.x)
    // a(cross(u,v))=cross(o,v)
    // b(cross(u,v))=cross(o,u)
    Point2D o=t-s;
    i128 cuv=cross(u,v),cov=cross(o,v),cou=cross(o,u);
    return cov%cuv==0&&cou%cuv==0&&(cou/cuv%3+cov/cuv%3)%3==0;
}
bool cloud(){
    if(p[0]-p[1]!=q[0]-q[1])return 0;
    if(p[1]-p[2]!=q[1]-q[2])return 0;
    if(p[2]-p[0]!=q[2]-q[0])return 0;
    return intersect(p[0],p[1]-p[0],q[0],q[2]-q[0]);
}
inline void inv(int x){
    if(x==0)p[0]=p[1]+p[2]-p[0];
    if(x==1)p[1]=p[2]+p[0]-p[1];
    if(x==2)p[2]=p[0]+p[1]-p[2];
}
void MoLing_qwq(){
    ll x,y;
    for(int i=0;i<=2;++i)scanf("%lld%lld",&x,&y),p[i]={x,y};
    for(int i=0;i<=2;++i)scanf("%lld%lld",&x,&y),q[i]={x,y};
    if(cloud()){puts("Yes");return;}
    inv(0);
    if(cloud()){puts("Yes");return;}
    inv(1);
    if(cloud()){puts("Yes");return;}
    inv(1);
    inv(2);
    if(cloud()){puts("Yes");return;}
    inv(0);
    if(cloud()){puts("Yes");return;}
    inv(0);
    inv(1);
    if(cloud()){puts("Yes");return;}
    puts("No");
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)MoLing_qwq();
    return 0;
}