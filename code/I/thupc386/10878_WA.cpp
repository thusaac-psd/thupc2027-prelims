#include <bits/stdc++.h>
#define int long long
using namespace std;

struct node{int x,y;};

int xa1,ya1,xb1,yb1,xc1,yc1;
int xa2,ya2,xb2,yb2,xc2,yc2;

node calc(int x1,int y1,int x2,int y2,int x3,int y3){return {x2+x3-x1,y2+y3-y1};}
bool check(int xa,int ya,int xb,int yb,int xc,int yc){
    int cx=xa2-xa,cy=ya2-ya;
    return (xb+cx==xb2&&xc+cx==xc2&&yb+cy==yb2&&yc+cy==yc2);
}
int exgcd(int a,int b,int &x,int &y) {
    if(!b){
        x=1;
        y=0;
        return a;
    }else{
        int d=exgcd(b,a%b,y,x);
        y-=a/b*x;
        return d;
    }
}
//ax+ny=b
int minx(int a,int n,int b) {
    int x,y;
    int d=exgcd(a,n,x,y);
    if(b%d)return -1;
    n/=d;
    return (x*(b/d)%n+n)%n;
}
void solve(){
    cin>>xa1>>ya1>>xb1>>yb1>>xc1>>yc1;
    cin>>xa2>>ya2>>xb2>>yb2>>xc2>>yc2;
    if(xa1>xa2){
        swap(xa1,xa2);swap(ya1,ya2);
        swap(xb1,xb2);swap(yb1,yb2);
        swap(xc1,xc2);swap(yc1,yc2);
    }
    if(!check(xa1,ya1,xb1,yb1,xc1,yc1)){
        node d;
        int flag=1;
        d=calc(xa1,ya1,xb1,yb1,xc1,yc1);
        if(flag&&check(d.x,d.y,xb1,yb1,xc1,yc1)){
            flag=0;
            xa1=d.x;ya1=d.y;
        }
        d=calc(xb1,yb1,xa1,ya1,xc1,yc1);
        if(flag&&check(xa1,ya1,d.x,d.y,xc1,yc1)){
            flag=0;
            xb1=d.x;yb1=d.y;
        }
        d=calc(xc1,yc1,xa1,ya1,xb1,yb1);
        if(flag&&check(xa1,ya1,xb1,yb1,d.x,d.y)){
            flag=0;
            xc1=d.x;yc1=d.y;
        }
        if(flag){cout<<"No\n";return;}
    }
    // cout<<xa1<<' '<<ya1<<' '<<xb1<<' '<<yb1<<' '<<xc1<<' '<<yc1<<endl;
    int cx=xa2-xa1,cy=ya2-ya1;
    node v1={xb1-xa1,yb1-ya1},v2={xc1-xa1,yc1-ya1};
    int stpx=0,stpy=0;
    if(cx!=0){
        if(v1.x<0){v1.x*=-1;v1.y*=-1;}
        if(v2.x<0){v2.x*=-1;v2.y*=-1;}
        // cout<<v1.x<<' '<<v2.x<<' '<<v1.y<<' '<<v2.y<<' '<<cx<<' '<<cy<<endl;
        if(v1.x==0||v2.x==0){
            if(v1.x==0)swap(v1,v2);
            if(cx%v1.x==0){stpx=cx/v1.x;cy-=cx/v1.x*v1.y;}
            else{cout<<"No\n";return;}
        }else{
            int x=minx(v1.x,v2.x,cx);
            if(x==-1){cout<<"No\n";return;}
            // if((cx-v1.x*x)%v2.x!=0)cout<<"error\n";
            int y=(cx-v1.x*x)/v2.x;
            cy-=x*v1.y+y*v2.y;
            stpx=x;
            stpy=y;
        }
    }
    // cout<<cy<<'\n';
    int g=__gcd(v1.x,v2.x);
    if(abs(cy)%abs(v1.x*v2.y/g-v2.x*v1.y/g)==0){
        int t=cy/abs(v1.x*v2.y/g-v2.x*v1.y/g);//执行-v2.x/g次v1和v1.x/g次v2
        stpx-=v2.x/g*t;
        stpy+=v1.x/g*t;
        // cout<<stpx<<' '<<stpy<<'\n';
        if(abs(stpx-stpy)%3==0)cout<<"Yes\n";
        else cout<<"No\n";
    }
    else cout<<"No\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--)solve();
    return 0;
}