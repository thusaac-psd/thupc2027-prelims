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
__int128 i128abs(__int128 a){
    return a>0?a:-a;
}
struct Qint{
    __int128 a,b;
    void upd(){
        __int128 tmp=__gcd(i128abs(a),i128abs(b));
        a/=tmp,b/=tmp;
        if(b<0){
            a=-a,b=-b;
        }
    }
    Qint operator+(Qint t){
        Qint ans={a*t.b+b*t.a,b*t.b};
        ans.upd();
        return ans;
    }
    Qint operator-(Qint t){
        Qint ans={a*t.b-b*t.a,b*t.b};
        ans.upd();
        return ans;
    }
    Qint operator*(Qint t){
        Qint ans={a*t.a,b*t.b};
        ans.upd();
        return ans;
    }
    Qint operator/(Qint t){
        Qint ans={a*t.b,b*t.a};
        ans.upd();
        return ans;
    }
    bool operator<(Qint t){
        return a*t.b<b*t.a;
    }
};
Qint abs(Qint a){
    if(a.a>0){
        return a;
    }
    return Qint({-a.a,a.b});
}
bool check(array<Point,3> &x,array<Point,3> &p,int rotnum){
    if(dis(x[0],x[1])!=dis(p[0],p[1])||dis(x[0],x[2])!=dis(p[0],p[2])||dis(x[1],x[2])!=dis(p[1],p[2])){
        return 0;
    }
    Point d=dis(x[0],p[0]),p1=dis(x[0],x[1]),p2=dis(x[0],x[2]);
    array<array<Qint,3>,2>tmp;
    tmp[0]={Qint({p1.x,1}),Qint({p2.x,1}),Qint({d.x,1})};
    tmp[1]={Qint({p1.y,1}),Qint({p2.y,1}),Qint({d.y,1})};
    if(abs(tmp[0][0])<abs(tmp[1][0])){
        swap(tmp[0],tmp[1]);
    }
    Qint t=tmp[0][0];
    for(auto &i:tmp[0]){
        i=i/t;
    }
    t=tmp[1][0];
    for(int i=0;i<=2;i++){
        tmp[1][i]=tmp[1][i]-tmp[0][i]*t;
    }
    t=tmp[1][1];
    for(auto &i:tmp[1]){
        i=i/t;
    }
    t=tmp[0][1];
    for(int i=1;i<=2;i++){
        tmp[0][i]=tmp[0][i]-tmp[1][i]*t;
    }
    if(tmp[0][2].b!=1||tmp[1][2].b!=1){
        return 0;
    }
    ll a=tmp[0][2].a,b=tmp[1][2].a,cnt=0;
    cnt+=a-b;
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