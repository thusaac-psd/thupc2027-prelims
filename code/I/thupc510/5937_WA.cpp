#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define debug(a) cout<<#a<<"="<<a<<" "
using namespace std;
struct Point{
    ll x,y;
    Point(){}
    Point(ll x,ll y):x(x),y(y){}
    friend bool operator<(const Point&a,const Point&b){
        return a.x!=b.x?a.x<b.x:a.y<b.y;
    }
    friend bool operator==(const Point&a,const Point&b){
        return a.x==b.x&&a.y==b.y;
    }
    friend Point operator-(const Point&a,const Point&b){
        return Point(a.x-b.x,a.y-b.y);
    }
    friend Point operator+(const Point&a,const Point&b){
        return Point(a.x+b.x,a.y+b.y);
    }
    ll len2(){
        return x*x+y*y;
    }
};
ll dot(const Point&a,const Point&b){
    return a.x*b.x+a.y*b.y;
}
ll cross(const Point&a,const Point&b){
    return a.x*b.y-b.x*a.y;
}
ll cross(const Point&a,const Point&b,const Point&o){
    return cross(a-o,b-o);
}
vector<Point> q;
bool sol(vector<Point> p){
    ll sp=abs(cross(p[0],p[1],p[2]));
    ll sq=abs(cross(q[0],q[1],q[2]));
    if(sp!=sq)return false;
    
    for(int i=0;i<3;++i){
        int j=(i+1)%3,k=(i+2)%3;
        Point ax=p[j]+p[k]-p[i];
        Point ay=p[i]+(p[k]-p[j])+(p[k]-p[i]);
        ll s=abs(cross(p[i],ax,ay));
        Point a=q[i]-p[i];
        ll s1=cross(q[i],ax,p[i]);
        if(s1%s!=0)return false;
        ll s2=cross(q[i],ay,q[i]);
        if(s2%s!=0)return false;
        // ll s1=cross(q[i],p[j],p[k])
    }
    return true;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    q.resize(3);
    int T;cin>>T;
    while(T--)
{
    vector<Point> p(3);
    for(int i=0;i<3;++i)cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;++i)cin>>q[i].x>>q[i].y;
    if(sol(p))cout<<"Yes\n";
    else cout<<"No\n";
}
    return 0;
}