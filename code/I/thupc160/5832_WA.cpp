#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pb push_back
#define us(n) (1ll<<(n))
#define si(V) (int)(V).size()
#define I(i,l,r) for(auto i=(l);i<(r);++i)
#define O(i,l,r) for(auto i=(l);i<=(r);++i)
#define U(i,r,l) for(auto i=(r);i>=(l);--i)
#define For(x,V) for(const auto &x:(V))
#define X(x) (cerr<<__LINE__<<' '<<#x<<" = "<<(x)<<endl)

using namespace std;
using ll=long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;
using vi=vector<int>;
using vl=vector<ll>;

template<typename T> T& omax(T& a,T b) { return a=max(a,b); }
template<typename T> T& omin(T& a,T b) { return a=min(a,b); }

bool bgM;

char gc() {
    static char buf[us(20)],*p1,*p2;
    return p1==p2&&(p2=(p1=buf)+fread(buf,1,us(20),stdin),p1==p2)?EOF:*p1++;
}
ll ri() {
    bool f=0; ll x=0; char c;
    while(c=gc(),!isdigit(c)) if(c=='-') f=1;
    while(isdigit(c)) x=(x<<1)+(x<<3)+(c^48),c=gc();
    return f?-x:x;
}
char rc() { char c; while(c=gc(),isspace(c)); return c; }

const int M=1;
struct mint {
    int x;
    constexpr mint():x(0) {}
    constexpr mint(ll v):x(0) { x=v%M; if(x<0) x+=M; }
    constexpr mint& operator+=(mint a) { if((x+=a.x)>=M) x-=M; return *this; }
    constexpr mint& operator-=(mint a) { if((x-=a.x)<0) x+=M; return *this; }
    constexpr mint& operator*=(mint a) { x=(ll)x*a.x%M; return *this; }
    constexpr friend mint operator+(mint a,mint b) { return a+=b; }
    constexpr friend mint operator-(mint a,mint b) { return a-=b; }
    constexpr friend mint operator*(mint a,mint b) { return a*=b; }
    constexpr friend mint Pow(mint a,ll b) { mint x=1; for(;b;b>>=1,a*=a) if(b&1) x*=a; return x; }
    constexpr friend mint Inv(mint a) { return Pow(a,M-2); }
    friend ostream& operator<<(ostream& o,mint a) { return o<<a.x; }
};

const int inf=0x3f3f3f3f;
const ll infl=0x3f3f3f3f3f3f3f3f;

const int Fn=1+10;
mint fac[Fn],gac[Fn],inv[Fn];
mint bn(int n,int m) { return n<m||m<0?0:fac[n]*gac[m]*gac[n-m]; }
void minit() {
    fac[0]=gac[0]=inv[1]=1; O(i,2,Fn-1) inv[i]=0-inv[M%i]*(M/i);
    O(i,1,Fn-1) fac[i]=fac[i-1]*i,gac[i]=gac[i-1]*inv[i];
}

namespace _ {
struct node {
    int x,y;
    node operator-(const node &a) const {
        return (node){x-a.x,y-a.y};
    }
    bool operator==(const node &a) const {
        return x==a.x&&y==a.y;
    }
} p[3],q[3];

void _() {
    O(i,0,2) p[i].x=ri(),p[i].y=ri();
    O(i,0,2) q[i].x=ri(),q[i].y=ri();
    node a=p[1]-p[2],b=p[2]-p[0];
    // cerr<<a.x<<' '<<a.y<<endl;
    // cerr<<b.x<<' '<<b.y<<endl;
    O(x,0,2) {
        node c=q[x]-p[x];
        int w1=a.y*c.x-c.y*a.x,w2=a.y*b.x-b.y*a.x;
        if(w1%w2==0) {
            int k2=w1/w2;
            // X(k2);
            if((c.x-k2*b.x)%a.x==0) {
                int k1=(c.x-k2*b.x)/a.x;
                // X(k1);
                if(((k1+k2)%3!=0)) 
                { cout<<"No"<<endl; return; }
            } else { cout<<"No"<<endl; return; }
        } else { cout<<"No"<<endl; return; }
    }
    cout<<"Yes"<<endl;
}

void _start() {
    // minit();
}

}

bool edM;

signed main() {
    // freopen("in.txt","r",stdin);
    // freopen("I.in","r",stdin);
    // freopen("I.out","w",stdout);
    ios::sync_with_stdio(false); 
    cerr<<"Memory: "<<fabs(&bgM-&edM)/1024/1024<<"M\n";
    int T=ri();
    _::_start();
    O(i,1,T) {
        _::_();
    }
    cerr<<"Time: "<<(double)clock()<<"ms\n";
    return 0;
}

/*
g++ I.cpp -o a -std=c++14 -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -Wall -Wextra "-Wl,--stack=1000000000" -Wall -Wextra && a <in.txt  >out.txt  2>err.txt
g++ I.cpp -o a -std=c++14 -O2 "-Wl,--stack=1000000000" -Wall -Wextra && a <in.txt  >out.txt  2>err.txt
*/