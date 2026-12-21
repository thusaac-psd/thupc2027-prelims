#include <bits/stdc++.h>
#define endl '\n'
#define float long double
using namespace std;
template< typename T > using v = vector< T >;
using T=long long;

T eps=0;
bool in_eps(int x) {
    return x==0;
}
struct point {
    T x,y;
    point operator-()const{return {-x,-y};}
    point operator-(point r)const{ return {x-r.x,y-r.y}; }
    point operator+(point r)const{ return {x+r.x,y+r.y}; }
    point operator*(T k)    const{ return {x*k,y*k}; }
    point operator/(T k)    const{ return {x/k,y/k}; }
    T operator*(point r)const  { return x*r.x + y*r.y; }
    T operator^(point r)const  { return x*r.y - y*r.x; }
    bool operator==(point const& r)const{ return in_eps(x-r.x) && in_eps(y-r.y); }
    int toleft(point r)const{ auto t=(*this)^r; return (t>eps)-(t< -eps);}
};
namespace f {
    using T=long double;
    struct point {
        T x,y;
        point operator-()const{return {-x,-y};}
        point operator-(point r)const{ return {x-r.x,y-r.y}; }
        point operator+(point r)const{ return {x+r.x,y+r.y}; }
        point operator*(T k)    const{ return {x*k,y*k}; }
        point operator/(T k)    const{ return {x/k,y/k}; }
        T operator*(point r)const  { return x*r.x + y*r.y; }
        T operator^(point r)const  { return x*r.y - y*r.x; }
        int toleft(point r)const{ auto t=(*this)^r; return (t>eps)-(t< -eps);}
    };
}

// 直线
struct Line
{
    f::point p,v;  // p 为直线上一点，v 为方向向量
    // 必须用浮点数
    f::point inter(const Line &a) const {return p+v*((a.v^(p-a.p))/(v^a.v));}  // 直线交点
};
f::point p2f(point p) {
    return {(float)(p.x),(float)(p.y)};
}
#define int long long
void task() {
    array<point,3> p;
    array<point,3> q;
    for (int i=0;i<3;i++) {
        cin>>p[i].x>>p[i].y;
    }
    for (int i=0;i<3;i++) {
        cin>>q[i].x>>q[i].y;
    }
    point d1=p[0]+p[1]-p[2]*2;
    point d2=p[1]+p[2]-p[0]*2;
    auto reach=[&](point a,point b) {
        auto pt=Line(p2f(a),p2f(d1)).inter(Line(p2f(b),p2f(d2)));
        int x=round(pt.x);
        int y=round(pt.y);
        int t1=d1.x?(x-a.x)/d1.x:(y-a.y)/d1.y;
        int t2=d2.x?(b.x-x)/d2.x:(b.y-y)/d2.y;
        return a+d1*t1+d2*t2==b;
    };
    v<array<point,3>> hv;
    auto same=[&](array<point,3> x,array<point,3> y) {
        array<point,3> d;
        for (int i=0;i<3;i++) {
            d[i]=x[i]-y[i];
        }
        return d[0]==d[1] && d[1]==d[2];
    };
    auto in=[&](array<point,3> x) {
        for (auto y:hv) {
            if (same(x,y))return 1;
        }
        return 0;
    };
    int ans=0;
    auto dfs=[&](auto &&self,array<point,3> x)->void {
        if (in(x))return;
        hv.push_back(x);
        if (same(x, q)) {
            ans |= reach(x[0], q[0]);
        }
        for (int i = 0; i < 3; i++) {
            auto y = x;
            y[i] = x[0] + x[1] + x[2] - x[i] * 2;
            self(self, y);
        }
    };
    dfs(dfs,p);
    cout<<(ans?"Yes":"No")<<endl;
}
signed main() {
    ios::sync_with_stdio( false );
    cin.tie(nullptr);
    int t=1;
    cin>>t;
    while(t--){
        task();
    }
}




















