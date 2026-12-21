#include<bits/stdc++.h>
#define int long long 
using namespace std;
struct nd{
    int x,y;
    void it(){
        cin>>x>>y;
    }
    nd operator + (nd a){
        return nd{x+a.x,y+a.y};
    }
    nd operator - (){
        return nd{-x,-y};
    }
    nd operator - (nd a){
        return nd{x-a.x,y-a.y};
    }
    nd operator * (int a){
        return nd{x*a,y*a};
    }
    bool operator == (nd a){
        return x==a.x && y==a.y;
    }
    bool operator != (nd a){
        return !(x==a.x && y==a.y);
    }
};
bool ck(nd t,int gx,int gy,int &m){
    if (gx==0 && gy==0){
        if (t.x==0 && t.y==0){
            m=0;
            return 1;
        }
        return 0;
    }
    if (gx==0){
        if (t.x!=0 || t.y%gy!=0) return 0;
        m=t.y/gy;
        return 1;
    }
    if (gy==0){
        if (t.y!=0 || t.x%gx!=0) return 0;
        m=t.x/gx;
        return 1;
    }
    if (t.x%gx!=0 || t.y%gy!=0) return 0;
    int mx=t.x/gx,my=t.y/gy;
    if (mx!=my) return 0;
    m=mx;
    return 1;
}
array<nd,3> cg(int id,nd p1,nd p2,nd p3){
    if (id==0){
        return {p1,p2,p3};
    }
    if (id==1){
        return {-p1+p2+p3,p2,p3};
    }
    if (id==2){
        return {p1,p1-p2+p3,p3};
    }
    if (id==3){
        return {p1,p2,p1+p2-p3};
    }
    if (id==4){
        return {-p2+p3*2,p1-p2+p3,p3};
    }
    return {-p1+p2+p3,-p1+p3*2,p3};
}
int ab(int x){
    return x>0?x:-x;
}
void sl(){
    nd p1,p2,p3,q1,q2,q3;
    p1.it();
    p2.it();
    p3.it();
    q1.it();
    q2.it();
    q3.it();
    int gx=__gcd(ab(p1.x-p2.x),ab(p2.x-p3.x)),gy=__gcd(ab(p1.y-p2.y),ab(p2.y-p3.y));
    for (int i=0;i<6;i++){
        array<nd,3> a=cg(i,p1,p2,p3);
        nd vc=q1-a[0];
        // cout<<"ck"<<" "<<i<<" "<<vc.x<<" "<<(q2-a[1]).x<<" "<<(q3-a[2]).x<<endl;
        if (q2-a[1]!=vc || q3-a[2]!=vc) continue;
        
        int m;
        if (ck(vc,gx,gy,m)){
            cout<<"Yes\n";
            return ;
        }
    }
    cout<<"No\n";
}
signed main(){
    int _=1;
    cin>>_;
    while (_--){
        sl();
    }
}