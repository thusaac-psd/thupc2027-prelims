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
double a[3][4],sol[4];
pair<int,int> fj(node p,node x,node y) {
    a[1][1]=x.x,a[1][2]=y.x,a[1][3]=p.x;
    a[2][1]=x.y,a[2][2]=y.y,a[2][3]=p.y;
    int cur=1;
    for(int i=1;i<=2;++i) {
        int k=cur;
        for(int j=cur;j<=2;++j)
            if(fabs(a[j][i])>fabs(a[k][i])) k=j;
        if (fabs(a[k][i])<=eps) continue;
        for(int j=1;j<=3;++j) swap(a[cur][j],a[k][j]);
        for(int j=1;j<=2;++j)
            if(j!=cur) {
                double tmp=a[j][i]/a[cur][i];
                for(int k=cur;k<3;++k) a[j][k]-=a[cur][k]*tmp;
            }
        cur++;
    }
    if(cur<=2) return {0,1};
    else for(int i=1;i<=2;++i) sol[i]=a[i][3]/a[i][i];
    int k=sol[1];
    if(sol[1]-k>eps) return {0,1};
    k=sol[2];
    if(sol[2]-k>eps) return {0,1};
    return {sol[1],sol[2]};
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