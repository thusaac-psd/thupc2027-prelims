#include<bits/stdc++.h>
using namespace std;
#define int long long
struct node{
    int x,y;
    node operator + (const node & B) const {return {x+B.x,y+B.y};}
    node operator - (const node & B) const {return {x-B.x,y-B.y};}
    bool operator == (const node & B) const {return x==B.x&&y==B.y;}
    node rev(){return {-x,-y};}
}p[3],q[3];
struct arr{
    node p1,a,b;
};
vector<arr>v;
void add(node p1,node a,node b){
    for(auto [P,A,B]:v)if(A==a&&B==b)return;
    v.push_back({p1,a,b});
}
int cr(node a,node b){return a.x*b.y-a.y*b.x;}
bool chk(node d,node a,node b){
    int D=cr(a,b);
    int A=cr(d,b);
    int B=cr(a,d);
    if(A%D||B%D)return 0;
    int dif=A/D-B/D;
    return dif%3==0;
}
void solve(){
    for(int i=0;i<3;i++)cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;i++)cin>>q[i].x>>q[i].y;
    v.clear();
    v.push_back({p[0],p[1]-p[0],p[2]-p[0]});
    for(int i=0;i<v.size();i++){
        auto [p1,a,b]=v[i];
        add(p1+a+b,b.rev(),a.rev());
        add(p1,b-a,b);
        add(p1,a,a-b);
    }
    node A=q[1]-q[0],B=q[2]-q[0];
    for(auto [p1,a,b]:v){
        if(!(A==a&&B==b))continue;
        node d=q[0]-p1;
        if(chk(d,a,b)){
            cout<<"Yes\n";
            return;
        }
    }
    cout<<"No\n";
    return;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--)solve();
    return 0;
}
/*
a b c d e f
c+e-a d+f-b c d e f
c+e-a d+f-b 2e-a 2f-b e f
c+e-a d+f-b 2e-a 2f-b e f
*/