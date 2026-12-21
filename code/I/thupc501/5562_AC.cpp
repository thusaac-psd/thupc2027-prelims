#include <bits/stdc++.h>
using namespace std;
#define int long long
#define Int __int128
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second
#define SZ(x) ((int)(x).size())
typedef vector<int> VI;
typedef long long ll;
typedef pair<int,int> PII;
const ll MOD=998244353;
// head
struct Point
{
    int x,y;
    Point operator-(const Point& q) {return {x-q.x,y-q.y};}
    bool operator<(const Point& q)const {return x!=q.x?x<q.x:y<q.y;}
    bool operator!=(const Point& q)const {return x!=q.x||y!=q.y;}
}p[3],q[3],pp[3],qq[3];
Int cross(Point p,Point q){return (Int)p.x*q.y-(Int)p.y*q.x;}
void work()
{
    for(int i=0;i<3;i++) cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;i++) cin>>q[i].x>>q[i].y;
    pp[0]=p[1]-p[0],pp[1]=p[2]-p[1],pp[2]=p[0]-p[2];
    qq[0]=q[1]-q[0],qq[1]=q[2]-q[1],qq[2]=q[0]-q[2];
    sort(pp,pp+3);sort(qq,qq+3);
    if(pp[0]!=qq[0]||pp[1]!=qq[1]||pp[2]!=qq[2]) {cout<<"No\n";return ;}
    Point u=p[1]-p[0],v=p[2]-p[0],d=q[0]-p[0];
    Int D=cross(u,v),xx=cross(d,v),yy=cross(u,d);
    if(xx%D!=0||yy%D!=0) {cout<<"No\n";return ;}
    if((xx/D-yy/D)%3==0) cout<<"Yes\n";
    else cout<<"No\n";
}
signed main()
{
    cin.tie(nullptr);
    ios::sync_with_stdio(false);

    int T;cin>>T;
    while(T--) work();
}