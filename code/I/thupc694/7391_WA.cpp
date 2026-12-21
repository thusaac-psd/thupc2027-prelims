#include<bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
using ll=long long;
using ull=unsigned long long;
struct Point{
    ll x,y;
    bool operator!=(Point t){
        return x!=t.x||y!=t.y;
    }
    bool operator==(Point t){
        return x==t.x&&y==t.y;
    }
    Point operator+(Point t){
        return {x+t.x,y+t.y};
    }
    Point operator*(int t){
        return {x*t,y*t};
    }
};
Point dis(Point a,Point b){
    return {b.x-a.x,b.y-a.y};
}
pair<ll,ll>exgcd(ll a,ll b){
    if(b==0){
        return {1,0}; 
    }
    auto t=exgcd(b,a%b);
    return {t.second,t.first-a/b*t.second};
}
ll gcd(ll a,ll b){
    return __gcd(labs(a),labs(b));
}
bool isint(long double t){
    return fabsl(t-roundl(t))<1e-9;
}
long double fixangle(long double t){
    return t<0?t+M_PIf64x:t;
}
bool check(array<Point,3> &x,array<Point,3> &p,int rotnum){
    if(dis(x[0],x[1])!=dis(p[0],p[1])||dis(x[0],x[2])!=dis(p[0],p[2])||dis(x[1],x[2])!=dis(p[1],p[2])){
        return 0;
    }
    Point d=dis(x[0],p[0]),p1=dis(x[0],x[1]),p2=dis(x[0],x[2]);
    array<array<long double,3>,2>tmp;
    tmp[0]={p1.x,p2.x,d.x};
    tmp[1]={p1.y,p2.y,d.y};
    if(fabsl(tmp[0][0])<fabsl(tmp[1][0])){
        swap(tmp[0],tmp[1]);
    }
    long double t=tmp[0][0];
    for(auto &i:tmp[0]){
        i/=t;
    }
    t=tmp[1][0];
    for(int i=0;i<=2;i++){
        tmp[1][i]-=tmp[0][i]*t;
    }
    t=tmp[1][1];
    for(auto &i:tmp[1]){
        i/=t;
    }
    t=tmp[0][1];
    for(int i=1;i<=2;i++){
        tmp[0][i]-=tmp[1][i]*t;
    }
    if(!isint(tmp[0][2])||!isint(tmp[1][2])){
        return 0;
    }
    ll a=roundl(tmp[0][2]),b=roundl(tmp[1][2]),cnt=0;
    if(fixangle(atan2l(p1.y,p1.x))<fixangle(atan2l(p2.y,p2.x))){
        cnt+=a-b;
    }
    else{
        cnt+=b-a;
    }
    return ((cnt-rotnum)%3+3)%3==0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int tt;
    cin>>tt;
    while(tt--){
        int res=0;
        array<Point,3>x,p,t;
        for(auto &i:x){
            cin>>i.x>>i.y;
        }
        for(auto &i:p){
            cin>>i.x>>i.y;
        }
        for(int i=0;i<3;i++){
            t=x;
            res|=check(t,p,i);
            t=x;
            t[0]={x[1].x+x[2].x-x[0].x,x[1].y+x[2].y-x[0].y};
            res|=check(t,p,i);
            t=x;
            t[1]={x[0].x+x[2].x-x[1].x,x[0].y+x[2].y-x[1].y};
            res|=check(t,p,i);
            t=x;
            t[2]={x[1].x+x[0].x-x[2].x,x[1].y+x[0].y-x[2].y};
            res|=check(t,p,i);
            p={p[1],p[2],p[0]};
        }
        if(res==0){
            cout<<"No\n";
        }
        else{
            cout<<"Yes\n";
        }
    }
    return 0;
}