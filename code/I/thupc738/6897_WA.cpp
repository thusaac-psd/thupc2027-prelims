#include <bits/stdc++.h>
using namespace std;
#define int long long

int a, b, c, d, e, f;
int A, B, C, D, E, F;

__int128 bgcd(__int128 x, __int128 y){
    if(!y) return x;
    return bgcd(y,x%y);
}
int solve(__int128 a,__int128 b,__int128 c,__int128 d,__int128 e,__int128 f){
    if(!d){
        swap(a,b);swap(c,d);swap(e,f);
    }__int128 k=0,t=0;
    if(!c){
        if(!e){
            return (!a) && !(b%bgcd(d,f));
        }else{
            t=a/e;
            if((__int128)t*e!=a) return 0;
            if(!d) return (__int128)t*f==b;
            k=(b-(__int128)t*f)/d;
            return (__int128)d*k+(__int128)f*t==b;
        }
    }else{
        if(!f){
            swap(a,b);swap(c,d);swap(e,f);
        }
        if(!e){
            k=a/c;
            if((__int128)k*c!=a) return 0;
            if(!f) return (__int128)k*d==b;
            t=(b-(__int128)k*d)/f;
            return (__int128)d*k+(__int128)f*t==b;
        }else{
            __int128 tk=(__int128)e*d-(__int128)c*f;
            __int128 tb=(__int128)a*d-(__int128)b*c;
            if(!tk){
                if(tb) return 0;
                else{
                    return !(b%bgcd(d,f));
                }
            }
            t=tb/tk;
            if(t*tk!=tb) return 0;
            k=(a-e*t)/c;
            return c*k+e*t==a;
        }
    }
} // ll

void ck() {
    if (solve(A - a, B - b, 3 * e - 3 * c, 3 * f - 3 * d, 3 * e - 3 * a, 3 * f - 3 * b)) puts("Yes");
    else {
        a = c + e - a;
        b = d + f - b;
        c = a + e - c;
        d = b + f - d;
        e = a + c - e;
        f = b + d - f;
        c = a + e - c;
        d = b + f - d;
        if (solve(A - a, B - b, 3 * e - 3 * c, 3 * f - 3 * d, 3 * e - 3 * a, 3 * f - 3 * b)) puts("Yes");
        else puts("No");
    } 
}

void run()
{
    scanf("%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &e, &f);
    scanf("%lld%lld%lld%lld%lld%lld", &A, &B, &C, &D, &E, &F);
    // ck(); return;
    for (int i = 1; i <= 2; ++i) {
        e = a + c - e;
        f = b + d - f;
        // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
        if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
        c = a + e - c;
        d = b + f - d;
        // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
        if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
        a = c + e - a;
        b = d + f - b;
        // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
        if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
    } puts("No");
}

main()
{
    int T; scanf("%lld", &T);
    while (T--) run();
    return 0;
}