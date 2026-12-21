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
bool check(array<Point,3> &x,array<Point,3> &p,int rotnum){
    if(dis(x[0],x[1])!=dis(p[0],p[1])||dis(x[0],x[2])!=dis(p[0],p[2])||dis(x[1],x[2])!=dis(p[1],p[2])){
        return 0;
    }
    Point d=dis(x[0],p[0]),p1=dis(x[0],x[1]),p2=dis(x[0],x[2]);
    if(d.x%__gcd(p1.x,p2.x)!=0||d.y%__gcd(p1.y,p2.y)!=0){
        return 0;
    }
    auto ans1=exgcd(p1.x,p2.x),ans2=exgcd(p1.y,p2.y);
    ans1.first*=d.x/__gcd(p1.x,p2.x);
    ans1.second*=d.x/__gcd(p1.x,p2.x);
    ans2.first*=d.y/__gcd(p1.y,p2.y);
    ans2.second*=d.y/__gcd(p1.y,p2.y);
    return x[0]+p1*(ans1.first+ans2.first)+p2*(ans1.second+ans2.second)==p[0]&&((ans1.first+ans2.first-rotnum)%3+3)%3==((ans1.second+ans2.second)%3+3)%3;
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