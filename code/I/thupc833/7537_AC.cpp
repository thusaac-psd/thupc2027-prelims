#include<bits/stdc++.h>
using namespace std;
#define ll long long
struct P{
    ll x,y;
    bool operator < (const P& B)const{
        return ((this->x)==B.x?(this->y)<B.y:(this->x)<B.x);
    }
};
#define mp make_pair
map<pair<P,P>,int> haha(P u,P v){
    map<pair<P,P>,int>vis;
    queue<pair<P,P> >q;
    q.push(mp(u,v));
    vis[mp(u,v)]=1;
    while(!q.empty()){
        P tu=q.front().first,tv=q.front().second;
        // cout<<"QWQ "<<tu.x<<' '<<tu.y<<' '<<tv.x<<' '<<tv.y<<'\n';
        q.pop();
        P du={-tv.x,-tv.y},dv={-tu.x,-tu.y};
        if(!vis[mp(du,dv)])vis[mp(du,dv)]=1,q.push(mp(du,dv));
        du={tv.x-tu.x,tv.y-tu.y},dv=tv;
        if(!vis[mp(du,dv)])vis[mp(du,dv)]=1,q.push(mp(du,dv));
        du=tu,dv={tu.x-tv.x,tu.y-tv.y};
        if(!vis[mp(du,dv)])vis[mp(du,dv)]=1,q.push(mp(du,dv));
    }
    return vis;
}
void work(){
    int p1x,p1y,p2x,p2y,p3x,p3y,q1x,q1y,q2x,q2y,q3x,q3y;
    cin>>p1x>>p1y>>p2x>>p2y>>p3x>>p3y
       >>q1x>>q1y>>q2x>>q2y>>q3x>>q3y;
    P p1={p1x,p1y},p2={p2x,p2y},p3={p3x,p3y},
      q1={q1x,q1y},q2={q2x,q2y},q3={q3x,q3y};
    P u={p2.x-p1.x,p2.y-p1.y},v={p3.x-p1.x,p3.y-p1.y},
      uq={q2.x-q1.x,q2.y-q1.y},vq={q3.x-q1.x,q3.y-q1.y};
    auto tmp=haha(u,v);
    if(!tmp[mp(uq,vq)]){
        cout<<"No\n";
        return;
    }
    ll D=u.x*v.y-u.y*v.x;
    ll dx=q1.x-p1.x,dy=q1.y-p1.y;
    ll a0=dx*v.y-dy*v.x,b0=u.x*dy-u.y*dx;
    if(a0%D!=0||b0%D!=0){
        cout<<"No\n";
        return;
    }
    a0=a0/D,b0=b0/D;
    ll ma=(a0%3+3)%3,mb=(b0%3+3)%3;
    if((ma+2*mb)%3==0)cout<<"Yes\n";
    else cout<<"No\n";
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0);
    int _;cin>>_;
    while(_--)work();
    return 0;
}