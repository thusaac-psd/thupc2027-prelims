#include<bits/stdc++.h>
#define rep(i, l, r) for (int i=l, _=r; i<=_; i++)
#define ll long long
using namespace std;
struct coord{
    ll x, y;
    coord operator - (const coord &b) const{return {x-b.x, y-b.y};}
    bool operator == (const coord &b) const{return x==b.x&&y==b.y;}
    bool operator < (const coord &b) const {return x<b.x||x==b.x&&y<b.y;}
} a[5], b[5], v1[4], v2[4];
bool solve() {
    rep(i, 1, 3) cin>>a[i].x>>a[i].y;
    a[4]=a[1];
    rep(i, 1, 3) cin>>b[i].x>>b[i].y;
    b[4]=b[1];
    rep(i, 1, 3) v1[i]=a[i+1]-a[i], v2[i]=b[i+1]-b[i];
    sort(v1+1, v1+4); sort(v2+1, v2+4);
    // rep(i, 1, 3) cout<<v1[i].x<<" "<<v1[i].y<<endl;
    // rep(i, 1, 3) cout<<v2[i].x<<" "<<v2[i].y<<endl;
    rep(i, 1, 3) if (!(v1[i]==v2[i])) return 0;
    ll dx=(b[1]-a[1]).x, dy=(b[1]-a[1]).y;
    ll x1=v1[1].x, y1=v1[1].y, x2=v1[2].x, y2=v1[2].y, fm=y1*x2-y2*x1;
    if ((y1*dx-x1*dy)%fm!=0||(y2*dx-x2*dy)%fm!=0) return 0;
    ll k1=(y2*dx-x2*dy)/(-fm), k2=(y1*dx-x1*dy)/fm;
    // cout<<k1<<" "<<k2<<endl;
    return (k1+k2)%3==0;
}
int main() {
    #ifndef ONLINE_JUDGE
    freopen("test.in", "r", stdin);
    freopen("test.out", "w", stdout);
    #endif
    ios::sync_with_stdio(0);cin.tie(0); cout.tie(0);
    int T; cin>>T;
    while (T--) {
        puts(solve()?"Yes":"No");
    }
}