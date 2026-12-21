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
    node a=p[2]-p[0],b=p[0]-p[1];
    auto check=[&](array<int,3> V) ->bool {
        O(x,0,2) {
            int y=(x+1)%3;
            if(p[y]-p[x]==q[V[y]]-q[V[x]]||p[y]-p[x]==q[V[x]]-q[V[y]]) {
            } else return 0;
        }
        return 1;
    } ;
    bool flg=0;
    flg|=check({0,1,2});
    flg|=check({0,2,1});
    flg|=check({1,0,2});
    flg|=check({1,2,0});
    flg|=check({2,0,1});
    flg|=check({2,1,0});
    if(!flg) { cout<<"No"<<endl; return; }
    // cerr<<a.x<<' '<<a.y<<endl;
    // cerr<<b.x<<' '<<b.y<<endl;
    O(x,0,2) {
        node c=q[x]-p[x];
        // cerr<<c.x<<' '<<c.y<<endl;
        int w1=a.y*c.x-c.y*a.x,w2=a.y*b.x-b.y*a.x;
        if(w2==0) { cout<<"No"<<endl; return; }
        // X(w1); X(w2);
        if(w1%w2==0) {
            int k2=w1/w2;
            int k1=a.x?(c.x-k2*b.x)/a.x:(c.y-k2*b.y)/a.y;
            // X(k2); X(k1);
            if(k1*a.x+k2*b.x==c.x&&k1*a.y+k2*b.y==c.y) {
                if(((k1+k2)%3!=0)) { cout<<"No"<<endl; return; }
            } else { cout<<"No"<<endl; return; }
        } else { cout<<"No"<<endl; return; }
    }
    cout<<"Yes"<<endl;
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