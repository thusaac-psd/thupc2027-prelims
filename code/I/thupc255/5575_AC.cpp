#include<bits/stdc++.h>
using namespace std;
using LL=long long;
LL x[4],y[4],p[4],q[4];
inline bool check() {
    for (int i=0;i<3;i++) {
        if (x[1]-x[2]==p[1]-p[2]&&y[1]-y[2]==q[1]-q[2]&&x[1]-x[3]==p[1]-p[3]&&y[1]-y[3]==q[1]-q[3]) {
            LL A=x[2]-x[1],B=y[2]-y[1];
            LL C=x[3]-x[1],D=y[3]-y[1];
            LL E=p[1]-x[1],F=q[1]-y[1];
            LL Det=A*D-B*C;
            LL d1=E*D-F*C;
            LL d2=A*F-E*B;
            if (d1%Det==0&&d2%Det==0) {
                LL res=d1/Det-d2/Det;
                if ((res%3+3)%3==i) return 1;
            }
        }
        LL s=p[1],t=q[1];
        p[1]=p[2],q[1]=q[2];
        p[2]=p[3],q[2]=q[3];
        p[3]=s,q[3]=t;
    }
    return 0;
}
inline void solve() {
    scanf("%lld %lld %lld %lld %lld %lld",&x[1],&y[1],&x[2],&y[2],&x[3],&y[3]);
    scanf("%lld %lld %lld %lld %lld %lld",&p[1],&q[1],&p[2],&q[2],&p[3],&q[3]);
    if (check()) {
        puts("Yes");
        return;
    }
    p[1]=p[2]+p[3]-p[1];
    q[1]=q[2]+q[3]-q[1];
    if (check()) {
        puts("Yes");
        return;
    }
    puts("No");  
}
int main() {
    int T;
    scanf("%d",&T);
    while (T--) solve();
}