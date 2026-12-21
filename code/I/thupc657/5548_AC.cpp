#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
#define rep(x,l,r) for(int x=l;x<=r;x++)
#define per(x,r,l) for(int x=r;x>=l;x--)
#define pb push_back
#define mp make_pair
#define all(v) v.begin(),v.end()
#define unq(v) v.erase(unique(all(v)),v.end())

const int MOD=998244353,INF=1e9;
const ll LNF=1e18;
int power(int a,int k,int mod=MOD) {  
    a%=mod,k%=mod-1; if(k<0) k+=mod-1;
    int res=1; while(k) {
        if(k&1) res=1ll*res*a%mod;
        a=1ll*a*a%mod; k>>=1;
    } return res;
}
int gcd(int x,int y) {return y?gcd(y,x%y):x;}
void add(int &x,int y) {x=(x+y>=MOD?x+y-MOD:x+y);}
void sub(int &x,int y) {x=(x>=y?x-y:x-y+MOD);}
void chkmax(int &x,int y) {x<y?x=y:0;}
void chkmin(int &x,int y) {x>y?x=y:0;}

struct Point {
    ll x,y;
    Point(ll a=0,ll b=0): x(a),y(b) {}
    void init() {
        cin>>x>>y;
    }
} p[3],q[3];
Point operator + (Point A,Point B) {
    return Point(A.x+B.x,A.y+B.y);
}
Point operator - (Point A,Point B) {
    return Point(A.x-B.x,A.y-B.y);
}
Point operator - (Point B) {
    return Point(-B.x,-B.y);
}
bool operator == (Point A,Point B) {
    return A.x==B.x&&A.y==B.y;
}
bool operator != (Point A,Point B) {
    return !(A==B);
}

bool check(int i) {
    if(p[1]-p[0]==q[(i+1)%3]-q[i]&&p[2]-p[0]==q[(i+2)%3]-q[i]) {
        auto c=q[0]-p[0],a=p[1]-p[0],b=p[2]-p[0];
        __int128 d0=(__int128)a.x*b.y-(__int128)a.y*b.x;
        __int128 d1=(__int128)c.x*b.y-(__int128)c.y*b.x;
        __int128 d2=(__int128)a.x*c.y-(__int128)a.y*c.x;
        if(d0<0) d0=-d0,d1=-d1,d2=-d2;
        __int128 t=(d1-d2)/d0;
        if(t<0) t=-t;
        if(d1%d0==0&&d2%d0==0&&t%3==0) return 1;
        else return 0;
    } else {
        return 0;
    }
}
bool check2(int i) {
    if(p[1]-p[0]==q[i]-q[(i+2)%3]&&p[2]-p[0]==q[i]-q[(i+1)%3]) {
        auto c=q[0]-p[0],a=p[1]-p[0],b=p[2]-p[0];
        __int128 d0=(__int128)a.x*b.y-(__int128)a.y*b.x;
        __int128 d1=(__int128)c.x*b.y-(__int128)c.y*b.x;
        __int128 d2=(__int128)a.x*c.y-(__int128)a.y*c.x;
        if(d0<0) d0=-d0,d1=-d1,d2=-d2;
        __int128 t=(d1-d2)/d0;
        if(t<0) t=-t;
        if(d1%d0==0&&d2%d0==0&&t%3==0) return 1;
        else return 0;
    } else {
        return 0;
    }
}

void solve() {
    rep(i,0,2) p[i].init();
    rep(i,0,2) q[i].init();
    rep(i,0,2) {
        if(check(i)||check2(i)) {
            cout<<"Yes\n";
            return;
        }
    }
    cout<<"No\n";
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int t; cin>>t; while(t--) solve();
    return 0;
}