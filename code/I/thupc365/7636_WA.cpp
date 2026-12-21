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
    return x.x*x.x+x.y*x.y;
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
int r[10];
void solve(){
    for(int i=1;i<=3;i++) cin>>a[i].x>>a[i].y;
    for(int i=1;i<=3;i++) cin>>b[i].x>>b[i].y;
    point d1=a[2]-a[1],d2=a[3]-a[1];
    int ip=0;
    for(int i=1;i<=3;i++){
        d[i]=get(d1,d2,b[i]-a[1]);
        int x=floor(d[i].x),y=floor(d[i].y);
        if(cmp(x-d[i].x)&&cmp(y-d[i].y)){
            x=((x+2*y)%3+3)%3;
            if(x!=i-1) ip=1;
        }else ip=1;
    }
    r[1]=dis(d[1]-d[2]),r[2]=dis(d[1]-d[3]),r[3]=dis(d[2]-d[3]);
    sort(r+1,r+4);
    if(!ip&&r[1]==1&&r[2]==1&&r[3]==2) return cout<<"Yes\n",void();
    cout<<"No\n";
}
signed main(){
    int _;
    cin>>_;
    while(_--) solve();
    return 0;
}
//Ae1x+Be2x=e3x
//Ae1y+Be2y=e3y
