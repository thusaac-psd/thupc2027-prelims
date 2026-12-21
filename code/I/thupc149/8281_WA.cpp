#include <bits/stdc++.h>
using namespace std;

#define int __int128

inline int rd(){
    int s=0,w=0;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        w|=ch=='-';
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        s=s*10+(ch^48);
        ch=getchar();
    }
    return w?-s:s;
}



struct node{
    int x,y;
    bool operator==(const node &b)const{
        return x==b.x&&y==b.y;
    }
};

void get(node &b){
    int x,y;
    x=rd(),y=rd();
    b={x,y};
}
void out(node b){
    //cout<<'('<<b.x<<','<<b.y<<')'<<'\n';
}

bool ok(node p1,node p2,node p3,node q1,node q2,node q3){
    // out(p1),out(p2),out(p3);
    // out(q1),out(q2),out(q3);
    // cout<<'\n';
    if(p1==q1&&p2==q2&&p3==q3) return 1;
        // int a=p2.x-p1.x;
        // int b=p3.x-p2.x;
        // int c=p3.x-p1.x;
        // int d=p2.y-p1.y;
        // int e=p3.y-p2.y;
        // int f=p3.y-p1.y;
        // cout<<p2.x<<' '<<p1.x<<','<<a<<' '<<b<<' '<<c<<' '<<d<<' '<<e<<' '<<f<<'\n';
        // a=q2.x-q1.x;
        // b=q3.x-q2.x;
        // c=q3.x-q1.x;
        // d=q2.y-q1.y;
        // e=q3.y-q2.y;
        // f=q3.y-q1.y;
        // cout<<a<<' '<<b<<' '<<c<<' '<<d<<' '<<e<<' '<<f<<'\n';
    if((p2.x-p1.x)==(q2.x-q1.x)&&(p3.x-p2.x)==(q3.x-q2.x)&&(p3.x-p1.x)==(q3.x-q1.x)&&(p2.y-p1.y)==(q2.y-q1.y)&&(p3.y-p2.y)==(q3.y-q2.y)&&(p3.y-p1.y)==(q3.y-q1.y)){
        // cout<<"OK\n";
        int x12=q2.x-q1.x;
        int y12=q2.y-q1.y;
        int x32=q2.x-q3.x;
        int y32=q2.y-q3.y;
        int x13=q3.x-q1.x;
        int y13=q3.y-q1.y;
        int x23=q3.x-q2.x;
        int y23=q3.y-q2.y;

        int p1x,p2x,p3x;
        int p1y,p2y,p3y;
        //1,2=(1,2)
        p1x=x12+x32;//a
        p1y=y12+y32;//d
        p2x=x13+x12;//b
        p2y=y13+y12;//e
        p3x=x13+x23;//c
        p3y=y13+y23;//f
        // cout<<p1x<<' '<<p2y<<' '<<p3x<<' '<<p1y<<' '<<p2y<<' '<<p3y<<'\n';
        int X=q1.x-p1.x;
        int Y=q1.y-p1.y;
        int oo=__gcd(__gcd(__gcd(p1x,p2x),__gcd(p3x,p1y)),__gcd(p2y,p3y));
        if(X%oo!=0||Y%oo!=0) return 0;

        int rr1=__gcd(p1x*p2y-p1y*p2x,__gcd(p1x*p3y-p1y*p3x,p2x*p3y-p2y*p3x));
        //cout<<rr1<<'\n';
        if(rr1<0) rr1=-rr1;
        int k1=X*p1x-Y*p1y;
        int k2=X*p2x-Y*p2y;
        int k3=X*p3x-Y*p3y;
        if(k1<0) k1=-k1;
        if(k2<0) k2=-k2;
        if(k3<0) k3=-k3;
        if(k1%rr1!=0||k2%rr1!=0||k3%rr1!=0){
            return 0;
        }
        return 1;
        // if(g1==0&&g2==0) return p1==q1&&p2==q2&&p3==q3;
        // else if(g1==0) return 
        // if(g1!=0&&g2!=0) 
    }
    else{
        return 0;
    }
}

void solve(){
    node p1,p2,p3;
    node q1,q2,q3;
    get(p1),get(p2),get(p3);
    get(q1),get(q2),get(q3);

    node rp1=p1,rp2=p2,rp3;
    rp3.x=p1.x+p2.x-p3.x;
    rp3.y=p1.y+p2.y-p3.y;

    for(int i=1;i<=3;++i){
        if(ok(p1,p2,p3,q1,q2,q3)||ok(rp1,rp2,rp3,q1,q2,q3)){
            cout<<"Yes\n";
            return;
        }
        p1=rp1,p3=rp3;
        p2.x=rp1.x+rp3.x-rp2.x;
        p2.y=rp1.y+rp3.y-rp2.y;


        rp1=p1,rp2=p2;
        rp3.x=p1.x+p2.x-p3.x;
        rp3.y=p1.y+p2.y-p3.y;
    }

    cout<<"No\n";
}

signed main(){
    // freopen("I.out","w",stdout);
    int T=rd();
    while(T--){
        solve();
    }
}