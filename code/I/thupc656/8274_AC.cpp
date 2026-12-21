#include<bits/stdc++.h>
#define ll long long
#define int long long
#define pii pair<ll,ll>
using namespace std;

const ll inf=9e18;

struct Point{
    ll x,y;
};

Point operator+(Point A,Point B){
    return {A.x+B.x,A.y+B.y};
}

Point flip(Point P,Point A,Point B){
    return {A.x+B.x-P.x,A.y+B.y-P.y};
}

bool cmp(Point A,Point B){
    if(A.x==B.x)return A.y<B.y;
    return A.x<B.x;
}

struct Frac{
    ll p,q;
};

struct Triangle{
    Point A[3];
    Point getMin(){
        Point res=A[0];
        for(int i=1;i<3;i++){
            if(cmp(res,A[i])==0){
                res=A[i];
            }
        }
        return res;
    }
    void move(){
        Triangle t;
        t.A[0]=A[2],t.A[1]=A[0],t.A[2]=A[1];
        A[0]=t.A[0],A[1]=t.A[1],A[2]=t.A[2];
    }
    void move(int times){
        while(times--)this->move();
    }
};

bool operator==(Point A,Point B){
    return A.x==B.x && A.y==B.y;
}

bool operator==(Triangle A,Triangle B){
    return A.A[0]==B.A[0] && A.A[1]==B.A[1] && A.A[2]==B.A[2];
}

struct Vector{
    int dx,dy;
    void init(Point A,Point B){
        dx=A.x-B.x,dy=A.y-B.y;
        if(dx==0 && dy<0)dy=-dy;
        if(dx<0)dx=-dx,dy=-dy;
    }
};

bool cmp2(Vector A,Vector B){
    if(A.dx==B.dx)return A.dy<B.dy;
    return A.dx<B.dx;
}

bool quandeng(Triangle A,Triangle B){
    vector<Vector> edA,edB;
    for(int i=0;i<3;i++){
        for(int j=i+1;j<3;j++){
            Vector v;
            v.init(A.A[i],A.A[j]);
            edA.push_back(v);
            v.init(B.A[i],B.A[j]);
            edB.push_back(v);
        }
    }
    sort(edA.begin(),edA.end(),cmp2);
    sort(edB.begin(),edB.end(),cmp2);
    return edA==edB;
}

bool operator<(Vector A,Vector B){
    if(A.dx==B.dx)return A.dy<B.dy;
    return A.dx<B.dx;
}

bool operator==(Vector A,Vector B){
    return A.dx==B.dx && A.dy==B.dy;
}

pii reachable(Vector d,Vector v1,Vector v2){
    ll t1=v1.dy*v2.dx-v2.dy*v1.dx,t2=d.dx*v1.dy-d.dy*v1.dx;
    // cerr<<"*"<<t1<<" "<<t2<<endl;
    if(t2%t1)return {inf,inf};
    ll b=t2/t1;
    t1=v2.dy*v1.dx-v1.dy*v2.dx,t2=d.dx*v2.dy-d.dy*v2.dx;
    if(t2%t1)return {inf,inf};
    ll a=t2/t1;
    // cerr<<"^"<<d.dx<<" "<<d.dy<<" "<<v1.dx<<" "<<v1.dy<<" "<<v2.dx<<" "<<v2.dy<<endl;
    // cerr<<b<<endl;
    return {a,b};
}

Vector getV(Point A,Point B){
    return {B.x-A.x,B.y-A.y};
}

bool work(Triangle A,Triangle B){
    Vector v1=getV(A.A[0],A.A[1]),v2=getV(A.A[0],A.A[2]);
    auto [a,b]=reachable
    (getV(A.getMin(),B.getMin()),v1,v2);
    if(a==inf && b==inf)return false;
    // cerr<<v1.dx<<" "<<v1.dy<<" "<<v2.dx<<" "<<v2.dy<<endl;
    // cerr<<A.getMin().x<<" "<<A.getMin().y<<" "<<B.getMin().x<<" "<<B.getMin().y<<endl;
    // cerr<<a<<","<<b<<"  "<<(a%3+3)%3+((-b)%3+3)%3<<endl;
    for(int i=0;i<3;i++){
        A.A[i].x+=a*v1.dx+b*v2.dx;
        A.A[i].y+=a*v1.dy+b*v2.dy;
        // cerr<<A.A[i].x<<","<<A.A[i].y<<endl;
    }
    A.move((a%3+3)%3+((-b)%3+3)%3);
    return A==B;
}

void solve(){
    Triangle A,B;
    cin>>A.A[0].x>>A.A[0].y>>A.A[1].x>>A.A[1].y>>A.A[2].x>>A.A[2].y;
    cin>>B.A[0].x>>B.A[0].y>>B.A[1].x>>B.A[1].y>>B.A[2].x>>B.A[2].y;
    if(work(A,B)){
        cout<<"Yes\n";
        return;
    }
    A={flip(A.A[0],A.A[1],A.A[2]),A.A[1],A.A[2]};
    if(work(A,B)){
        cout<<"Yes\n";
        return;
    }
    cout<<"No\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)solve();
    return 0;
}