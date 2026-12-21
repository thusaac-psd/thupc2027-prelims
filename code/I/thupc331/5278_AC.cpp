#include<bits/stdc++.h>
#define int long long
#define For(i,a,b) for(int i=(a);i<=(b);++i)
#define Rof(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
const int Maxn=2e5;

struct Point{int x,y;} p[4],q[4],a[4],b[4],rp[4];
inline bool operator<(Point a,Point b)
{return a.x<b.x || (a.x==b.x && a.y<b.y);}
inline Point operator-(Point a,Point b)
{return (Point){a.x-b.x,a.y-b.y};}
inline bool operator==(Point a,Point b)
{return a.x==b.x && a.y==b.y;}

inline void Work()
{
    Point va=p[2]-p[1],vb=p[3]-p[1],d=b[1]-a[1];
    int k=va.x*vb.y-vb.x*va.y;
    int sx=d.x*vb.y-vb.x*d.y;
    int sy=va.x*d.y-d.x*va.y;
    if(sx%k!=0) {cout<<"No\n"; return;}
    if(sy%k!=0) {cout<<"No\n"; return;}
    sx/=k,sy/=k;
    int t=(sx+sy*2)%3; t=(t%3+3)%3;
    For(i,1,3)
    {
        int j=(i-1+t)%3+1;
        rp[i]=q[j]-p[i];
    }
    For(i,2,3) if(!(rp[i]==rp[1])) {cout<<"No\n"; return;}
    cout<<"Yes\n"; return;
}
inline void Solve()
{
    For(i,1,3) cin>>p[i].x>>p[i].y;
    For(i,1,3) cin>>q[i].x>>q[i].y;
    For(i,1,3) a[i]=p[i],b[i]=q[i];
    sort(a+1,a+4),sort(b+1,b+4);
    if(a[1]-a[2]==b[1]-b[2] && a[1]-a[3]==b[1]-b[3] && a[2]-a[3]==b[2]-b[3])
    {
        // 正延拓
        Work(); return;
    }
    q[1].x=q[2].x+q[3].x-q[1].x;
    q[1].y=q[2].y+q[3].y-q[1].y;
    For(i,1,3) b[i]=q[i];
    sort(b+1,b+4);
    if(a[1]-a[2]==b[1]-b[2] && a[1]-a[3]==b[1]-b[3] && a[2]-a[3]==b[2]-b[3])
    {
        // 负延拓
        Work(); return;
    }
    cout<<"No\n";
}

signed main()
{
    // freopen("1.in","r",stdin);

    int T; cin>>T;
    while(T--) Solve();
    return 0;
}