#include<bits/stdc++.h>
#define rep(i, j, k) for(int i=(j); i<=(k); ++i)
#define per(i, j, k) for(int i=(j); i>=(k); --i)
#define file(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define debug(a...) _debug(#a, a)
using namespace std;
template<class T> void _debug(const char *s, T x){cout<<s<<'='<<x<<endl;}
template<class T, class... Nxt> void _debug(const char *s, T x, Nxt... nxt){
    int d=0;
    while(d||*s!=',') d+=*s=='(', d-=*s==')', cout<<*s++;
    cout<<'='<<x<<',';
    _debug(s+1, nxt...);
}
// #define int long long
#define int __int128_t
struct node{
    int x, y;
    node(int x=0, int y=0):x(x), y(y) {}
};

// ostream&operator<<(ostream&c,node a){return c<<'('<<a.x<<", "<<a.y<<')';}
node operator+(node a, node b){return node(a.x+b.x, a.y+b.y);}
node operator-(node a, node b){return node(a.x-b.x, a.y-b.y);}
node operator*(int x, node a){return node(a.x*x, a.y*x);}
bool operator==(const node &a, const node &b){return a.x==b.x && a.y==b.y;}
bool operator!=(const node &a, const node &b){return a.x!=b.x || a.y!=b.y;}

int read(){
    int x=0, f=1;
    char c;
    while(!isdigit(c=getchar())){
        if(c=='-') f=-1;
    }
    do x=x*10+c-48;while(isdigit(c=getchar()));
    return x*f;
}

struct tp{
    node a, b, c;
    void init(){
        a.x=read(), a.y=read(), b.x=read(), b.y=read(), c.x=read(), c.y=read();
        // cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y;
    }
};

void flp(tp &a, int o){
    if(o==0) a.a=a.b+a.c-a.a;
    else if(o==1) a.b=a.a+a.c-a.b;
    else a.c=a.a+a.b-a.c;
}

bool sim(tp a, tp b){
    if(a.c-a.a!=b.c-b.a || a.b-a.a!=b.b-b.a) return 0;
    return 1;
}

bool ck(tp a, tp b){
    if(!sim(a, b)) return 0;
    node t=b.a-a.a, x, y;
    {
        tp z=a;
        flp(z, 0), flp(z, 1), flp(z, 2), flp(z, 1);
        assert(sim(a, z));
        x=z.a-a.a;
    }
    {
        tp z=a;
        flp(z, 0), flp(z, 1), flp(z, 2), flp(z, 0), flp(z, 1), flp(z, 2);
        assert(sim(a, z));
        y=z.a-a.a;
    }
    assert(x.x || x.y);
    assert(y.x || y.y);
    int _1=(x.x*y.y-x.y*y.x), _2=t.x*y.y-t.y*y.x;
    assert(_1);
    if(_2%_1) return 0;
    int A=_2/_1, B=y.x==0?(t.y-A*x.y)/y.y:(t.x-A*x.x)/y.x;
    if(A*x+B*y!=t) return 0;
    assert(A*x+B*y==t);
    return 1;
}

void run(){
    tp a, b;
    a.init(), b.init();
    bool res=[&]()->bool {
        if(ck(a, b)) return 1;
        flp(a, 1);
        if(ck(a, b)) return 1;
        flp(a, 2);
        if(ck(a, b)) return 1;
        flp(a, 1);
        if(ck(a, b)) return 1;
        flp(a, 2);
        if(ck(a, b)) return 1;
        flp(a, 1);
        if(ck(a, b)) return 1;
        return 0;
    }();
    if(res) cout<<"yes\n";
    else cout<<"no\n";
}

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int t=read();
    while(t--) run();
}