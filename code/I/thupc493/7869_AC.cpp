#include<bits/stdc++.h>
using namespace std;
#define dbg(x) cerr<<#x":"<<(x)<<' '
#define dbe(x) cerr<<#x":"<<(x)<<'\n'
#define eb emplace_back
#define ep emplace
#define endl '\n'
using ll=long long;
using vi=vector<int>;
using vl=vector<ll>;
using tp=tuple<int,int>;
namespace geo{
    using db=long double;
    const db eps=1e-15;
    bool is0(db x){return -eps<=x&&x<=eps;}
    bool equ(db x,db y){return -eps<=x-y&&x-y<=eps;}
    struct Vec{
        db x,y;
        Vec(){}
        Vec(int x,int y):x(x),y(y){}
        Vec(db x,db y):x(x),y(y){}
        friend istream&operator>>(istream&is,Vec&v){return is>>v.x>>v.y;}
        friend ostream&operator<<(ostream&os,Vec&v){return os<<v.x<<' '<<v.y;}
        Vec&operator+=(const Vec&v){return x+=v.x,y+=v.y,*this;}
        Vec&operator-=(const Vec&v){return x-=v.x,y-=v.y,*this;}
        Vec operator+(const Vec&v)const{return Vec(*this)+=v;}
        Vec operator-(const Vec&v)const{return Vec(*this)-=v;}
        db operator*(const Vec&v)const{return x*v.y-y*v.x;}
        db len(){return hypot(x,y);}
        bool operator==(const Vec&v)const{return equ(x,v.x)&&equ(y,v.y);}
        bool operator!=(const Vec&v)const{return !equ(x,v.x)||!equ(y,v.y);}
    };
    Vec dc(Vec p1,Vec p2,Vec p3){return {p2.x+p3.x-p1.x,p2.y+p3.y-p1.y};}
    db dis(Vec p1,Vec p2,Vec p3){return (p1-p2)*(p3-p2);}
}
using namespace geo;
tuple<ll,bool>bs(db d1,db d2){
    ll o=d2/d1;
    if(equ(d1*o,d2))return {o,1};
    if(equ(d1*(o+1),d2))return {o+1,1};
    if(equ(d1*(o-1),d2))return {o-1,1};
    return {0,0};
}
bool chk(Vec p1,Vec p2,Vec p3,Vec q1,Vec q2,Vec q3){
    Vec f1=p1-q1,f2=p2-q2,f3=p3-q3;
    if(f1!=f2||f1!=f3||p1-p2!=q1-q2||p2-p3!=q2-q3||p3-p1!=q3-q1)return false;
    auto [o1,b1]=bs(dis(p1,p2,p3),dis(p2,q2,q3));
    auto [o2,b2]=bs(dis(p2,p1,p3),dis(p3,q3,q1));
    auto [o3,b3]=bs(dis(p3,p1,p2),dis(p1,q1,q2));
    if(!b1||!b2||!b3)return false;
    return (o2+o3)%3==0;
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin>>T;
    while(T--){
        Vec p1,p2,p3,q1,q2,q3;
        cin>>p1>>p2>>p3>>q1>>q2>>q3;
        Vec r1=dc(p1,p2,p3),r2=dc(p2,p1,p3),r3=dc(p3,p1,p2);
        cout<<(chk(p1,p2,p3,q1,q2,q3)||
               chk(r1,p2,p3,q1,q2,q3)||
               chk(p1,r2,p3,q1,q2,q3)||
               chk(p1,p2,r3,q1,q2,q3)||
               chk(r1,p2,dc(p3,p2,r1),q1,q2,q3)||
               chk(r1,dc(p2,p3,r1),p3,q1,q2,q3)?"Yes":"No")<<endl;
    }
    
    return 0;
}