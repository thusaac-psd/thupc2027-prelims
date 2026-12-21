#include <bits/stdc++.h>
#define zls rp++
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
using namespace std;
const ll inf=4e18;
const ll md=998244353;
const double eps=1e-9; 
struct node{
    ll x,y;
}p[5],q[5];
bool operator<(node a,node b){
    return a.x==b.x?a.y<b.y:a.x<b.x;
}
set<pair<pair<ll,ll>,pair<ll,ll>>>st={
    {{1,0},{0,1}},
    {{0,-1},{-1,0}},
    {{-1,1},{0,1}},
    {{1,0},{1,-1}},
    {{-1,1},{-1,0}},
    {{0,-1},{1,-1}},
};
void work(){
    for(int i=1;i<=3;i++)cin>>p[i].x>>p[i].y;
    for(int i=1;i<=3;i++)cin>>q[i].x>>q[i].y;
    int flag=1;
    for(int i=1;i<=3;i++)
        if(p[i].x!=q[i].x||p[i].y!=q[i].y){
            flag=0;
            break;
        }
    if(flag){
        cout<<"Yes\n";
        return ;
    }
    ll ux=p[2].x-p[1].x,uy=p[2].y-p[1].y;
    ll vx=p[3].x-p[1].x,vy=p[3].y-p[1].y;
    ll det=ux*vy-uy*vx;
    vector<pair<ll,ll>>ok;
    for(int i=1;i<=3;i++){
        ll dx=q[i].x-p[1].x,dy=q[i].y-p[1].y;
        ll a=dx*vy-dy*vx,b=ux*dy-uy*dx;
        if(a%det!=0||b%det!=0){
            cout<<"No\n";
            return ;
        }
        a/=det,b/=det;
        ok.push_back({a,b}); 
    }
    ll ax=ok[0].first,ay=ok[0].second;
    ll ux2=ok[1].first-ax,uy2=ok[1].second-ay;
    ll vx2=ok[2].first-ax,vy2=ok[2].second-ay;
    if((ax-ay)%3!=0){
        cout<<"No\n";
        return ;
    }
    cout<<(st.count({{ux2,uy2},{vx2,vy2}})?"Yes\n":"No\n");
}
int main(){
//    freopen(".in","r",stdin);
//    freopen(".out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin>>T;
    while(T--)work();
    return 0;
}
