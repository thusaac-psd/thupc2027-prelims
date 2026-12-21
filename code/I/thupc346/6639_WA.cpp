#include <cstdint>
#include <cassert>
#include <cstring>

#include <iostream>
#include <string>

#define RNG(V_, A_, B_, ...) for (int V_ = (A_), V_##_END = (B_) __VA_OPT__(, ) __VA_ARGS__; V_ <= V_##_END; V_++)
#define IRNG(V_, A_, B_, ...) for (int V_ = (A_), V_##_END = (B_) __VA_OPT__(, ) __VA_ARGS__; V_ >= V_##_END; V_--)

#define FAIL() do{ cout<<"No\n"; return; }while(0)

using namespace std;
using i64 = int64_t;

constexpr int MAXN=2e6+10;

struct Pt{ i64 x,y; };

void case_main(){
    Pt A,B,C, R,S,T;
    cin>>A.x>>A.y, cin>>B.x>>B.y, cin>>C.x>>C.y, cin>>R.x>>R.y, cin>>S.x>>S.y, cin>>T.x>>T.y;
    B.x-=A.x,B.y-=A.y, C.x-=A.x,C.y-=A.y, R.x-=A.x,R.y-=A.y, S.x-=A.x,S.y-=A.y, T.x-=A.x,T.y-=A.y;
    i64 p=B.x*C.y-C.x*B.y;
    assert(p!=0);
    
    if((C.y*R.x-C.x*R.y)%p) FAIL();
    R.x=(C.y*R.x-C.x*R.y)/p;
    if((-B.y*R.x+B.x*R.y)%p) FAIL();
    R.y=(-B.y*R.x+B.x*R.y)/p;

    if((C.y*S.x-C.x*S.y)%p) FAIL();
    S.x=(C.y*S.x-C.x*S.y)/p;
    if((-B.y*S.x+B.x*S.y)%p) FAIL();
    S.y=(-B.y*S.x+B.x*S.y)/p;

    if((C.y*T.x-C.x*T.y)%p) FAIL();
    T.x=(C.y*T.x-C.x*T.y)/p;
    if((-B.y*T.x+B.x*T.y)%p) FAIL();
    T.y=(-B.y*T.x+B.x*T.y)/p;

    {
        int a=((R.x-S.x)*(R.x-S.x)+(R.y-S.y)*(R.y-S.y))==1;
        int b=((R.x-T.x)*(R.x-T.x)+(R.y-T.y)*(R.y-T.y))==1;
        int c=((T.x-S.x)*(T.x-S.x)+(T.y-S.y)*(T.y-S.y))==1;
        if(a+b+c!=2) FAIL();
    }
    if(((R.x-R.y)%3+3)%3 != 0) FAIL();
    if(((S.x-S.y)%3+3)%3 != 1) FAIL();
    if(((T.x-T.y)%3+3)%3 != 2) FAIL();
    cout<<"Yes\n";
}

int main(){
#ifdef _LOCAL_
    freopen("in","r",stdin);
//  freopen("out","r",stdout);
#endif
    ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
    int cas;
    cin>>cas;
//  cas=1;
    RNG(_,1,cas) case_main();
}
