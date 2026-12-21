#include<bits/stdc++.h>
using namespace std;
using Z=__int128_t;
struct P{Z x,y;};
P read(){
    int64_t x,y;
    cin>>x>>y;
    return {x,y};
}
P operator-(P a,P b){
    return {a.x-b.x,a.y-b.y};
}
signed main(){
    int T;
    cin>>T;
    while(T--){
        P o=read(),a=read()-o,b=read()-o,q[3];
        Z d=a.x*b.y-a.y*b.x;
        bool flag=true;
        for(int i=0;i<3;i++){
            P w=read()-o;
            Z x=w.x*b.y-w.y*b.x,y=a.x*w.y-a.y*w.x;
            if(x%d||y%d)flag=false;
            x/=d;y/=d;q[i]={x,y};
            if((x-y-i)%3)flag=false;
        } 
        for(int i=0;i<3;i++){
            auto [x,y]=q[i]-q[(i+1)%3];
            if(!(x>=-1&&x<=1 )||!(y>=-1&&y<=1)||!(x+y>=-1&&x+y<=1))flag=false;
        }
        cout<<(flag?"Yes\n":"No\n");
    }
}