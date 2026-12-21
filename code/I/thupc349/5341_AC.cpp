#include <bits/stdc++.h>
using namespace std;
int t,ans;
struct P {
    __int128 x,y;
    inline void read() {
        int a,b;
        cin>>a>>b;
        x=a;
        y=b;
    }
} a,b,c,a2,b2,c2,x,y,z;
struct B_ {
    __int128 a,b,c;
    inline void add(__int128 x,__int128 y) {
        while (x) {
            __int128 a2=a,b2=b,k=a/x;
            a=x;
            b=y;
            x=a2-k*x;
            y=b2-k*y;
        }
        c=__gcd(c,y);
    }
    inline bool test(__int128 x,__int128 y) {
        if (!a&&!c) return x==0&&y==0;
        if (!a) return x==0&&y%c==0;
        return x%a==0&&(y-(x/a)*b)%c==0;
    }
} B;
inline void test() {
    __int128 dtx=x.x-a2.x,dty=x.y-a2.y;
    if (dtx==y.x-b2.x&&dtx==z.x-c2.x&&dty==y.y-b2.y&&dty==z.y-c2.y&&B.test(dtx,dty)) ans=1;
}
inline void F(P &a,P b,P c) {
    a.x=b.x+c.x-a.x;
    a.y=b.y+c.y-a.y;
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>t;
    for (int _=1;_<=t;++_) {
        a.read();
        b.read();
        c.read();
        x.read();
        y.read();
        z.read();
        B.a=B.b=B.c=0;
        B.add(2*a.x-b.x-c.x,2*a.y-b.y-c.y);
        B.add(2*b.x-a.x-c.x,2*b.y-a.y-c.y);
        B.add(2*c.x-a.x-b.x,2*c.y-a.y-b.y);
        ans=0;
        a2=a;
        b2=b;
        c2=c;
        test();
        F(a2,b2,c2);
        test();
        F(b2,a2,c2);
        test();
        F(c2,a2,b2);
        test();
        F(a2,b2,c2);
        test();
        F(b2,a2,c2);
        test();
        cout<<(ans?"Yes\n":"No\n");
    }
}