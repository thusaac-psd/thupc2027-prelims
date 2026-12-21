#include<bits/stdc++.h>
#define int long long
using namespace std;

struct Point
{
    int x,y;
    bool operator==(const Point &p)const{return (x == p.x) && (y == p.y);}
    Point operator-(const Point &p)const{return {x - p.x,y - p.y};}
    int operator*(const Point &p)const{return x * p.y - y * p.x;}
}x,y,z,u,v,w,a[3],b[3];

bool check(Point g1,Point g2,Point d)
{
    int tmp = g1 * g2;
    if(tmp)return (d * g2) % tmp == 0 && (g1 * d) % tmp == 0;
    if(g1 * d || g2 * d)return 0;
    if(g1.x || g2.x)return d.x % __gcd(g1.x,g2.x) == 0;
    if(g1.y || g2.y)return d.y % __gcd(g1.y,g2.y) == 0;
    return d.x == 0 && d.y == 0;
}
int p[3];
void solve()
{
    p[0] = 0;p[1] = 1;p[2] = 2;
    cin >> x.x >> x.y >> y.x >> y.y >> z.x >> z.y;a[0] = y - x;a[1] = z - y;a[2] = x - z;
    cin >> u.x >> u.y >> v.x >> v.y >> w.x >> w.y;b[0] = v - u;b[1] = w - v;b[2] = u - w;
    bool flag = 0;
    do{if(a[p[0]] == b[0] && a[p[1]] == b[1] && a[p[2]] == b[2]){flag = 1;break;}}while(next_permutation(p,p + 3));
    if(!flag)return cout << "No\n",void();
    cout << (check(a[0] - a[1],a[1] - a[2],u - x) ? "Yes\n" : "No\n");
}
signed main(){int T;cin >> T;while(T--)solve();}