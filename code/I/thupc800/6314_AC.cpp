#include<bits/stdc++.h>
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
using uint=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
void File(string s){freopen((s+".in").c_str(),"r",stdin),freopen((s+".out").c_str(),"w",stdout);}
template<typename T> inline void cmax(T &a, const T b){if(a<b)a=b;}
template<typename T> inline void cmin(T &a, const T b){if(a>b)a=b;}
inline void iofast(){cin.tie(0),cout.tie(0),ios::sync_with_stdio(0);}
const int inf=0x3f3f3f3f,P=998244353;
struct Point{
    ll x,y;
    friend Point operator-(Point a,Point b){return {a.x-b.x,a.y-b.y};}
    friend bool operator!=(Point a,Point b){return a.x!=b.x||a.y!=b.y;}
};
i128 gcd(i128 x,i128 y){
    if(!y)return x;
    return gcd(y,x%y);
}
bool judge(Point a,Point b,Point c,Point ta,Point tb,Point tc){
    if(a-b!=ta-tb||a-c!=ta-tc)return false;
    i128 X=a.x-ta.x,Y=a.y-ta.y;
    i128 A=b.x+c.x-2*a.x,B=b.y+c.y-2*a.y;
    b.x=a.x+c.x-b.x,b.y=a.y+c.y-b.y;
    i128 C=b.x+c.x-2*a.x,D=b.y+c.y-2*a.y;
    // debug("%lld %lld\n%lld %lld\n",A,B,C,D);
    if(A==0&&C==0&&X!=0)return false;
    if(B==0&&D==0&&Y!=0)return false;
    if(C*B-D*A==0){
        if(X*B-Y*A!=0)return false;
        if(A==0&&C==0)return X==0;
        if(X%gcd(A,C))return false;
        return true;
    }
    if((X*B-Y*A)%(C*B-D*A))return false;
    i128 y=(X*B-Y*A)/(C*B-D*A);
    if(A&&(X-y*C)%A)return false;
    if(B&&(Y-y*D)%B)return false;
    return true;
}
/*
x,y
x (a,b)
y (c,d)
ax+cy=A
bx+dy=B
*/
void solve(){
    Point a,b,c,ta,tb,tc;
    scanf("%lld%lld%lld%lld%lld%lld",&a.x,&a.y,&b.x,&b.y,&c.x,&c.y);
    scanf("%lld%lld%lld%lld%lld%lld",&ta.x,&ta.y,&tb.x,&tb.y,&tc.x,&tc.y);
    if(judge(a,b,c,ta,tb,tc))puts("Yes");
    else if(judge(a,b,{a.x+b.x-c.x,a.y+b.y-c.y},ta,tb,tc))puts("Yes");
    else if(judge(a,{a.x+c.x-b.x,a.y+c.y-b.y},c,ta,tb,tc))puts("Yes");
    else if(judge({b.x+c.x-a.x,b.y+c.y-a.y},b,c,ta,tb,tc))puts("Yes");
    else if(judge({b.x+c.x-a.x,b.y+c.y-a.y},{c.x*2-a.x,c.y*2-a.y},c,ta,tb,tc))puts("Yes");
    else if(judge({c.x*2-b.x,c.y*2-b.y},{a.x+c.x-b.x,a.y+c.y-b.y},c,ta,tb,tc))puts("Yes");
    else {
        puts("No");
        // debug("%lld %lld %lld %lld %lld %lld\n",a.x,a.y,b.x,b.y,c.x,c.y);
        // debug("%lld %lld %lld %lld %lld %lld\n",ta.x,ta.y,tb.x,tb.y,tc.x,tc.y);
        // assert(0);
    }
}
// judge direction first
// 
signed main(){
    // freopen("input.in","r",stdin);
    // freopen("output.out","w",stdout);
    int t;
    scanf("%d",&t);
    while(t--)solve();
    return 0;
}