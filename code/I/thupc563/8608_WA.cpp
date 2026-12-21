#include<bits/stdc++.h>
#define int long long
#define ull unsigned long long
#define N 200005
#define inf 1000000000
#define mod 998244353
#define eps 1e-9
using namespace std;
struct node{
    int x,y;
    bool operator ==(const node &t) {return x==t.x && y==t.y;}
};
struct pt{
    int x,y;
    bool operator <(const pt &t) const{
        if(x!=t.x) return x<t.x;
        return y<t.y;
    }
    void read() {cin>>x>>y;}
    node operator -(const pt &t) const{return {x-t.x,y-t.y};}
    bool operator ==(const pt &t) {return x==t.x && y==t.y;}
    pt operator +(const node &t) {return {x+t.x,y+t.y};}
};
pt inv(pt p) {return {-p.x,-p.y};}
struct tri{pt p1,p2,p3;};
pair<int,int> fj(node p,node x,node y) {
    if((x.x==0 && y.y==0) || (x.y==0 && y.x==0)) {
        int px=x.x+y.x;
        int py=x.y+y.y;
        if(p.x%px!=0 || p.y%py!=0) return {0,1};
        else if(x.x==0) return {p.y/py,p.x/px};
        else return {p.x/px,p.y/py};
    }
    int flg=0;
    if(y.x==0 || y.y==0) flg=1,swap(x,y);
    if(x.x==0) {
        if(p.x%y.x!=0) return {0,1};
        int q=p.x/y.x;
        if((p.y-y.y*q)%(x.y)!=0) return {0,1};
        int pp=(p.y-y.y*q)/(x.y);
        if(flg) return {q,pp};
        else return {pp,q};
    } else if(x.y==0) {
        if(p.y%y.y!=0) return {0,1};
        int q=p.y/y.y;
        if((p.x-y.x*q)%(x.x)!=0) return {0,1};
        int pp=(p.x-y.x*q)/(x.x);
        if(flg) return {q,pp};
        else return {pp,q};
    } else {
        int g=__gcd(y.x,y.y);
        int l=y.x*y.y/g;
        int tx=(x.x*l/y.x-x.y*l/y.y);
        int ax=(p.x*l/y.x-p.y*l/y.y);
        if(tx==0 || ax%tx!=0) return {0,1};
        int px=ax/tx;
        if((p.x-x.x*px)%y.x!=0) return {0,1};
        int qx=(p.x-x.x*px)/y.x;
        return {px,qx};
    }
}
bool mv(tri a,tri b) {
    if(b.p1-a.p1==b.p2-a.p2 && b.p2-a.p2==b.p3-a.p3) {
        auto [p,q]=fj(b.p1-a.p1,a.p2-a.p1,a.p3-a.p1);
        if((p+q*2)%3==0) return 1;
        else return 0; 
    }
    return 0;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>t;
    for(int o=1;o<=t;o++) {
        pt p1,p2,p3,p4,p5,p6;
        p1.read(),p2.read(),p3.read();
        p4.read(),p5.read(),p6.read();
        tri t1,t2,t3,t4,t5,t6,tt;
        t1={p1,p2,p3},tt={p4,p5,p6};
        t2={p2+(p3-p1),p2,p3};
        t3={p2+(p3-p1),p2,p2+(p2-p1)};
        t4={p2+(p2-p3),p2,p2+(p2-p1)};
        t5={p2+(p2-p3),p2,p2+(p1-p3)};
        t6={p1,p2,p2+(p1-p3)};
        if(mv(t1,tt) || mv(t2,tt) || mv(t3,tt) || mv(t4,tt) || mv(t5,tt) || mv(t6,tt)) cout<<"Yes\n";
        else cout<<"No\n";
    }
    return 0;
}