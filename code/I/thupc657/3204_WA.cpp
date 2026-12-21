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
    int x,y;
    Point(int a=0,int b=0): x(a),y(b) {}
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

void solve() {
    rep(i,0,2) p[i].init();
    rep(i,0,2) q[i].init();
    // return;
    if(p[1]-p[0]!=q[1]-q[0]) {
        q[0]=q[1]+q[2]-q[0];
    }
    if(p[1]-p[0]==q[1]-q[0]&&p[2]-p[0]==q[2]-q[0]) {
        auto c=q[0]-p[0],a=p[1]-p[0],b=p[2]-p[0];
        ll d0=(ll)a.x*b.y-(ll)a.y*b.x;
        ll d1=(ll)c.x*b.y-(ll)c.y*b.x;
        ll d2=(ll)a.x*c.y-(ll)a.y*c.x;
        d0=(d0<0?d0:-d0);
        d1=(d1<0?d1:-d1);
        d2=(d2<0?d2:-d2);
        if(d1%d0==0&&d2%d0==0&&((d1+d2)/d0)%2==0) cout<<"Yes\n";
        else cout<<"No\n";
    } else {
        cout<<"No\n";
    }
}

int main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int t; cin>>t; while(t--) solve();
    return 0;
}