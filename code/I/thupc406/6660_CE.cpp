#include<iostream>
#define int long long
using namespace std;
struct point{
    int x,y;
    point operator - (point a,point b){return {a.x-b.x,a.y-b.y};}
}p[3],q[3];
int cross(point a,point b){return a.x*b.y-a.y*b.x;}
bool chk(point v){
    if(v.x==0&&(v.y==1||v.y==-1)) return 1;
    if(v.y==0&&(v.x==1||v.x==-1)) return 1;
    if((v.x==1||v.x==-1)&&v.y==-v.x) return 1;
    return 0;
}
int solve(){
    for(int i=0;i<3;i++) cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;i++) cin>>q[i].x>>q[i].y;
    point u=p[1]-p[0],v=p[2]-p[0];int cr=cross(u,v);
    for(int i=0;i<3;i++){
        point t=q[i]-p[0];
        int x=cross(t,v),y=cross(u,t);
        if(x%cr||y%cr){
            cout<<"No\n";
            return 0;
        }
        q[i]={x/cr,y/cr};
        if((q[i].x%3-q[i].y%3-(i==1)+(i==2))%3){
            cout<<"No\n";
            return 0;
        }
    }
    for(int i=0;i<3;i++){
        if(!chk(q[i]-q[(i+1)%3])){
            cout<<"No\n";
            return 0;
        }
    }    
    cout<<"Yes\n";
    return 0;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--) solve();
    return 0;
}