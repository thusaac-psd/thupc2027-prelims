/*
By missFree
*/
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define IO ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
int T;
struct nd {
    ll x,y;
    nd operator-(const nd &b) const{
        return {x-b.x,y-b.y};
    }
    bool operator<(const nd &b) const{
        return x==b.x?y<b.y:x<b.x;
    }
    bool operator==(const nd &b) const{
        return x==b.x&&y==b.y;
    }
}p[3],q[3],a[3],b[3];
ll chk(nd i,nd j){
    return i.x*j.y-i.y*j.x;
}
int main(){
    IO
    cin>>T;
    while(T--){
        for(int i=0;i<3;i++){
            cin>>p[i].x>>p[i].y;
        }
        for(int i=0;i<3;i++){
            cin>>q[i].x>>q[i].y;
        }
        for(int i=0;i<3;i++){
            a[i]=p[(i+1)%3]-p[(i+2)%3];
            b[i]=q[(i+1)%3]-q[(i+2)%3];
        }
        sort(a,a+3);
        sort(b,b+3);
        bool vis=0;
        for(int i=0;i<3;i++){
            if(!(a[i]==b[i])){
                cout<<"No\n";
                vis=1;
                break;
            }
        }
        if(vis) continue;
        nd u=p[1]-p[0],v=p[2]-p[0],d=q[0]-p[0];
        ll f=chk(u,v);
        ll x=chk(d,v),y=chk(u,d);
        if(x%f||y%f){
            cout<<"No\n";
            continue;
        }
        x/=f;
        y/=f;
        if((x%3-y%3)%3==0) cout<<"Yes\n";
        else cout<<"No\n";
    }
    return 0;
}