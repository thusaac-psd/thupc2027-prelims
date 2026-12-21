#include<bits/stdc++.h>
using namespace std;

using i64=long long;
using i128=__int128_t;

struct Point{
    i64 x,y;
};

inline Point delta(Point a,Point b){
    return(Point){a.x-b.x,a.y-b.y};
}

inline i64 exgcd(i64 a,i64 b,i64 &x,i64 &y){
    if(b==0){
        x=(a<0?-1:1);y=0;
        return abs(a);
    }
    i64 g=exgcd(b,a%b,y,x);
    y-=a/b*x;
    return g;
}

inline bool cmp(Point a,Point b){
    return (a.x==b.x)?(a.y<b.y):(a.x<b.x);
}

inline bool chk(Point p[],Point q[]){
    Point a[3],b[3];
    for(int i=0;i<=2;i++){
        int j=(i+1)%3;int k=(i+2)%3;
        a[i]=delta(p[j],p[k]);
        b[i]=delta(q[j],q[k]);
    }
    Point A=delta(a[1],a[2]),B=delta(a[2],a[0]);
    Point C=delta(q[0],p[0]);
    sort(a,a+3,cmp);sort(b,b+3,cmp);
    for(int i=0;i<=2;i++){
        if(a[i].x!=b[i].x or a[i].y!=b[i].y)
            return false;
    }
    i64 x,y;i64 g=exgcd(A.x,B.x,x,y);
    if(C.x%g!=0)
        return false;
    i128 X=(i128)x*(C.x/g);
    i128 Y=(i128)y*(C.x/g);
    i128 XX=(i128)A.y*(B.x/g)-(i128)B.y*(A.x/g);
    i128 YY=C.y-A.y*X-B.y*Y;
    return YY%XX==0;
}

int main(){
    int T;cin>>T;
    while(T--){
        Point p[3],q[3];
        for(int i=0;i<=2;i++)
            cin>>p[i].x>>p[i].y;
        for(int i=0;i<=2;i++)
            cin>>q[i].x>>q[i].y;
        puts(chk(p,q)?"Yes":"No");
    }
    return 0;
}
