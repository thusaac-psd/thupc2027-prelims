#include<bits/stdc++.h>
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define ll long long
#define pb push_back
#define mk make_pair
using namespace std;
ll dist(ll a,ll b,ll c,ll d){return (a-c)*(a-c)+(b-d)*(b-d);}
ll x[10],y[10],qx[10],qy[10];
ll s[10],t[10],a[10],b[10];
ll w[10][10] = {{0,0,0,0},{1,0,0,1},{0,-1,-1,0},{-1,1,0,1},{1,0,1,-1},{-1,1,-1,0},{0,-1,1,-1}};
void solve(){
    fr(i,1,9)t[i] = s[i] = a[i] = b[i] = 0;
    fr(i,1,3)cin>>x[i]>>y[i];
    fr(i,1,3)cin>>qx[i]>>qy[i];
    s[1]=dist(x[1],y[1],x[2],y[2]);
    s[2]=dist(x[2],y[2],x[3],y[3]);
    s[3]=dist(x[3],y[3],x[1],y[1]);
    t[1]=dist(qx[1],qy[1],qx[2],qy[2]);
    t[2]=dist(qx[2],qy[2],qx[3],qy[3]);
    t[3]=dist(qx[3],qy[3],qx[1],qy[1]);
    sort(t+1,t+4); sort(s+1,s+4);
    fr(i,1,3) if(s[i]!=t[i]){cout<<"No\n";return;}
    ll ux=x[2]-x[1],uy=y[2]-y[1],vx=x[3]-x[1],vy=y[3]-y[1],dt=ux*vy-uy*vx;
    fr(i,1,3){
        ll tx=qx[i]-x[i],ty=qy[i]-y[i],nx=tx*vy-ty*vx,ny=ux*ty-uy*tx;
        if(nx%dt||ny%dt){cout<<"No\n";return;}
        a[i] = nx/dt,b[i] = ny/dt;
    }
    bool fg = 0;
    fr(i,1,6)if(a[2]-a[1]+1==w[i][0]&&b[2]-b[1]==w[i][1]&&a[3]-a[1]==w[i][2]&&b[3]-b[1]+1==w[i][3]){
        fg = 1;
        break;
    }
    if(!fg){cout<<"No\n";return;}
    if(((a[1]%3)+3)%3!=((b[1]%3)+3)%3){cout<<"No\n";return;}
    cout<<"Yes\n";
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0); 
    int T;cin>>T;
    while(T--)solve();
    return 0;
}