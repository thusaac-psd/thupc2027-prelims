#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef long double db;
const db eps=1e-9;
bool cmp(db x){
    return fabs(x)<=eps;
}
struct point{
	db x,y;
	friend point operator-(const point& x,const point& y){
		return {x.x-y.x,x.y-y.y};
	}
	friend point operator+(const point& x,const point& y){
		return {x.x+y.x,x.y+y.y};
	}
    friend bool operator==(const point& x,const point& y){
        return cmp(x.x-y.x)&&cmp(x.y-y.y);
    }
}a[10],b[10],c[10],d[10];
db dis(point x){
    return sqrt(x.x*x.x+x.y*x.y);
}
int ip[10],iq[10];
db dk[10];
point get2(int a1,int b1,int c1,int a2,int b2,int c2){
    db delta=a1*b2-b1*a2;
    return {(c1*b2-b1*c2)/delta,(a1*c2-c1*a2)/delta};
}
point get(point x,point y,point z){
    return get2(x.x,y.x,z.x,x.y,y.y,z.y);
}
// int opt=0;
void solve(){
    // cerr<<++opt<<"\n";
    for(int i=1;i<=3;i++) cin>>a[i].x>>a[i].y;
    for(int i=1;i<=3;i++) cin>>b[i].x>>b[i].y,ip[i]=i;
    point d1=a[1]-a[2],d2=a[1]-a[3];
    do{
        for(int i=1;i<=3;i++) c[i]=b[ip[i]];
        for(int i=1;i<=3;i++) d[i]=get(d1,d2,a[i]-c[i]);
        if(d[1]==d[2]&&d[1]==d[3]){
            int x=round(d[1].x),y=round(d[1].y);
            if(cmp(x-d[1].x)&&cmp(y-d[1].y)){
                x=((x+2*y)%3+3)%3;
                for(int i=4;i<=6;i++) ip[i]=ip[i-3];
                for(int i=1;i<=3;i++) iq[i]=ip[i+x];
                if(iq[1]==1&&iq[2]==2&&iq[3]==3) return cout<<"Yes\n",void();
            }
        }
    }while(next_permutation(ip+1,ip+4));
    a[3].x=a[1].x+a[2].x-a[3].x;
    a[3].y=a[1].y+a[2].y-a[3].y;
    d1=a[1]-a[2],d2=a[1]-a[3];
    for(int i=1;i<=3;i++) ip[i]=i;
    do{
        for(int i=1;i<=3;i++) c[i]=b[ip[i]];
        for(int i=1;i<=3;i++) d[i]=get(d1,d2,a[i]-c[i]);
        if(d[1]==d[2]&&d[1]==d[3]){
            // cout<<d1.x<<" "<<d1.y<<" "<<d2.x<<" "<<d2.y<<"\n";
            // cout<<(a[1]-c[1]).x<<" "<<(a[1]-c[1]).y<<"\n";
            // cout<<fixed<<setprecision(3)<<" "<<d[1].x<<" "<<d[1].y<<"\n";
            // cout<<fixed<<setprecision(3)<<" "<<d[2].x<<" "<<d[2].y<<"\n";
            // cout<<fixed<<setprecision(3)<<" "<<d[3].x<<" "<<d[3].y<<"\n";
            int x=round(d[1].x),y=round(d[1].y);
            if(cmp(x-d[1].x)&&cmp(y-d[1].y)){
                // x=abs(x),y=abs(y);
                // cout<<x<<" "<<y<<"\n";
                // if(c[1].y>a[1].y) x=(3-x%3)%3;
                // if(c[1].x<a[1].x) y=(3-y%3)%3;
                x=((x+2*y)%3+3)%3;
                for(int i=4;i<=6;i++) ip[i]=ip[i-3];
                for(int i=1;i<=3;i++) iq[i]=ip[i+x];
                // for(int i=1;i<=3;i++) cerr<<iq[i]<<"\n";
                if(iq[1]==2&&iq[2]==3&&iq[3]==1) return cout<<"Yes\n",void();
            }
        }
    }while(next_permutation(ip+1,ip+4));
    cout<<"No\n";
    // cerr<<"\n";
}
signed main(){
    int _;
    cin>>_;
    while(_--) solve();
    return 0;
}
//Ae1x+Be2x=e3x
//Ae1y+Be2y=e3y
