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

template<typename T> T& omax(T& a,T b) { return a=max(a,b); }
template<typename T> T& omin(T& a,T b) { return a=min(a,b); }

bool bgM;

char gc() {
    static char buf[us(20)],*p1,*p2;
    return p1==p2&&(p2=(p1=buf)+fread(buf,1,us(20),stdin),p1==p2)?EOF:*p1++;
}
ll ri() {
    ll x; cin>>x; return x;
    // bool f=0; ll x=0; char c;
    // while(c=gc(),!isdigit(c)) if(c=='-') f=1;
    // while(isdigit(c)) x=(x<<1)+(x<<3)+(c^48),c=gc();
    // return f?-x:x;
}
char rc() { char c; while(c=gc(),isspace(c)); return c; }

const int inf=0x3f3f3f3f;
const ll infl=0x3f3f3f3f3f3f3f3f;


namespace Firefly{
    bool flag=0;
    struct node{
        int x,y;
        bool operator ==(const node& B)const{
            return x==B.x&&y==B.y;
        }
    }p[4],q[4];
    node f(node a,node b,node c){
        return {b.x+c.x-a.x,b.y+c.y-a.y};
    }

    void dfs(int step,node a,node b,node c){
        if(step>13)return;
        if(a==q[1]&&b==q[2]&&c==q[3]){
            flag=1;return;
        }
        dfs(step+1,f(a,b,c),b,c);
        dfs(step+1,a,f(b,a,c),c);
        dfs(step+1,a,b,f(c,a,b));
    }

    void main(){flag=0;
        node a,b,c;
        cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y;
        for(int i=1;i<=3;i++)cin>>q[i].x>>q[i].y;
        dfs(0,a,b,c);
        cout<<(flag?"Yes":"No")<<'\n';
    }
}

namespace _ {
struct node {
    int x,y;
    node operator+(const node &a) const {
        return (node){x+a.x,y+a.y};
    }
    node operator-(const node &a) const {
        return (node){x-a.x,y-a.y};
    }
    bool operator==(const node &a) const {
        return x==a.x&&y==a.y;
    }
    __int128 D() const {
        return (__int128)x*x+(__int128)y*y;
    }
} p[3],q[3];
namespace Firefly{
    bool flag=0;
    node f(node a,node b,node c){
        return {b.x+c.x-a.x,b.y+c.y-a.y};
    }

    void dfs(int step,node a,node b,node c){
        if(step>9)return;
        if(a==q[0]&&b==q[1]&&c==q[2]){
            flag=1;return;
        }
        dfs(step+1,f(a,b,c),b,c);
        dfs(step+1,a,f(b,a,c),c);
        dfs(step+1,a,b,f(c,a,b));
    }
}
void _() {
    O(i,0,2) p[i].x=ri(),p[i].y=ri();
    O(i,0,2) q[i].x=ri(),q[i].y=ri();
    for(ll t=1e18;t>=1;) {
        O(x,0,2) {
            int y=(x+1)%3;
            node c=p[y]-p[x]; c.x*=t; c.y*=t; 
            if((p[0]+c-q[0]).D()<(p[0]-q[0]).D()) { p[0]=p[0]+c,p[1]=p[1]+c,p[2]=p[2]+c; }
        }
        O(x,0,2) {
            int y=(x+1)%3;
            node c=p[x]-p[y]; c.x*=t; c.y*=t; 
            if((p[0]+c-q[0]).D()<(p[0]-q[0]).D()) { p[0]=p[0]+c,p[1]=p[1]+c,p[2]=p[2]+c; }
        }
        t=t*999/1000;
    }
    Firefly::flag=0;
    Firefly::dfs(0,p[0],p[1],p[2]);
    if(Firefly::flag) cout<<"Yes"<<endl;
    else cout<<"No"<<endl;
}

void _start() {
    // minit();
    mt19937 rd(random_device{}());
    cerr<<10000<<endl;
    O(i,0,10000) {
        O(j,0,5) cerr<<rd()%4<<' ';
        cerr<<endl;
        O(j,0,5) cerr<<rd()%4<<' ';
        cerr<<endl;
    }
}

}

bool edM;

signed main() {
    // freopen("in.txt","r",stdin);
    // freopen("I.in","r",stdin);
    // freopen("I.out","w",stdout);
    ios::sync_with_stdio(false); 
    // cerr<<"Memory: "<<fabs(&bgM-&edM)/1024/1024<<"M\n";
    int T=ri();
    // _::_start();
    O(i,1,T) {
        _::_();
        // Firefly::main();
    }
    cerr<<"Time: "<<(double)clock()<<"ms\n";
    return 0;
}

/*
g++ I.cpp -o aq -std=c++14 -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -Wall -Wextra "-Wl,--stack=1000000000" -Wall -Wextra && a <in.txt  >out.txt  2>err.txt
g++ I.cpp -o a -std=c++14 -O2 "-Wl,--stack=1000000000" -Wall -Wextra && a <in.txt  >out.txt  2>err.txt
*/