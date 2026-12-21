#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pi=pair<int,int>;
#define fi first
#define se second
template<typename T>void debug(char *s,T x){cerr<<s<<" = "<<x<<'\n';}
template<typename T,typename ...Ar>void debug(char*s,T x,Ar...y) {
    int dep=0;
    while(*s!=','||dep)dep+=(*s=='('?1:*s==')'?-1:0),cerr<<*s++;
    cerr<<" = "<<x<<", ",debug(s+1,y...);
}
#define gdb(...) debug((char*)#__VA_ARGS__,__VA_ARGS__)
const int N=1e5+5;
struct Point{
    ll x,y;
    Point():x(0),y(0){}
    Point(ll a,ll b):x(a),y(b){}
    bool operator==(const Point&t){return x==t.x&&y==t.y;}
    Point operator+(const Point&t){return Point(x+t.x,y+t.y);}
    Point operator-(const Point&t){return Point(x-t.x,y-t.y);}
    Point operator*(const int&t){return Point(x*t,y*t);}
};
Point p[3],q[3];
void solve() {
    for(int i=0;i<3;i++)cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;i++)cin>>q[i].x>>q[i].y;
    auto tr=[&]()->void {
        Point tmp=p[0];
        p[0]=p[1],p[1]=p[2],p[2]=tmp;
    };
    auto chk=[&]()->bool {
        return p[1]-p[0]==q[1]-q[0]&&p[2]-p[0]==q[2]-q[0];
    };
    auto slv=[&](int tt)->void {
        Point dx=(p[1]-p[0]),dy=(p[2]-p[0]),k=q[0]-p[0];
        ll dxx=dx.x*dy.y,dxy=dx.y*dy.x;
        ll kx=k.x*dy.y,ky=k.y*dy.x;
        // gdb(dxx,dxy,k.x,k.y);
        if(dxx==dxy) {
            if(!dx.x&&!dy.x) {
                if(k.x)cout<<"No\n";
                else cout<<"Yes\n";
                return;
            }
            if(k.x%__gcd(dx.x,dy.x)==0)cout<<"Yes\n";
            else cout<<"No\n";
            return;
        }
        if((kx-ky)%(dxx-dxy)!=0)return cout<<"No\n",void();
        ll x=(kx-ky)/(dxx-dxy);
        if((dy.x&&(k.x-x*dx.x)%dy.x!=0)||(dy.y&&(k.y-x*dx.y)%dy.y!=0))
            return cout<<"No\n",void();
        ll y=(dy.x?(k.x-x*dx.x)/dy.x:(dy.y?(k.y-x*dx.y)/dy.y:0));
        // gdb(x,y,tt);
        if(((x+2*y)%3+3)%3==(3-tt)%3)cout<<"Yes\n";
        else cout<<"No\n";
    };
    for(int i=0;i<3;i++,tr())if(chk())return slv(i);
    p[0]=p[1]+p[2]-p[0];
    for(int i=0;i<3;i++,tr())if(chk())return slv(i);
    cout<<"No\n";
}
int main() {
    #ifndef ONLINE_JUDGE
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
    #endif
    ios::sync_with_stdio(0),cin.tie(0);
    int tt;cin>>tt;
    while(tt--)solve();
    return 0;
}