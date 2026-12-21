#include <bits/stdc++.h>
using namespace std;
#define int long long

int a, b, c, d, e, f;
int A, B, C, D, E, F;

__int128 bgcd(__int128 x,__int128 y){
    if(!y) return x;
    return bgcd(y,x%y);
}
__int128 check(__int128 b,__int128 bcd){
    if(bcd<0) bcd=-bcd;
    if(bcd) return !(b%bcd);
    else return (b==0);
}
__int128 solve(__int128 a,__int128 b,__int128 c,__int128 d,__int128 e,__int128 f){
    if(!d){
        swap(a,b);swap(c,d);swap(e,f);
    }__int128 k=0,t=0;
    if(!c){
        if(!e){
            return (!a) && check(b,bgcd(d,f));
        }else{
            t=a/e;
            if(t*e!=a) return 0;
            if(!d) return t*f==b;
            k=(b-t*f)/d;
            return d*k+f*t==b;
        }
    }else{
        if(!f){
            swap(a,b);swap(c,d);swap(e,f);
        }
        if(!e){
            k=a/c;
            if(k*c!=a) return 0;
            if(!f) return k*d==b;
            t=(b-k*d)/f;
            return d*k+f*t==b;
        }else{
            __int128 tk=e*d-c*f;
            __int128 tb=a*d-b*c;
            if(!tk){
                if(tb) return 0;
                else{
                    return check(b,bgcd(d,f));
                }
            }
            t=tb/tk;
            if(t*tk!=tb) return 0;
            k=(a-e*t)/c;
            return c*k+e*t==a;
        }
    }
}

void ck() {
    // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
    // puts("!");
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
    // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
        if (solve(A - a, B - b, c + e - a * 2, d + f - b * 2, c + a - e * 2, b + d - f * 2)) puts("Yes");
        else puts("No");
    } 
}

void run()
{
    scanf("%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &e, &f);
    scanf("%lld%lld%lld%lld%lld%lld", &A, &B, &C, &D, &E, &F);
    // ck(); return;
    e = a + c - e;
    f = b + d - f;
    // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
    if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
    e = a + c - e;
    f = b + d - f;

    c = a + e - c;
    d = b + f - d;
    // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
    if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
    c = a + e - c;
    d = b + f - d;

    a = c + e - a;
    b = d + f - b;
    // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
    if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
    
    c = a + e - c;
    d = b + f - d;
    if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();

    a = c + e - a;
    b = d + f - b;
    // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
    if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();

    c = a + e - c;
    d = b + f - d;
    if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
    c = a + e - c;
    d = b + f - d;

    e = a + c - e;
    f = b + d - f;
    // printf("%d %d %d %d %d %d\n", a, b, c, d, e, f);
    if (c - a == C - A && d - b == D - B && e - a == E - A && f - b == F - B) return ck();
    e = a + c - e;
    f = b + d - f;
    puts("No");
}

main()
{
    int T; scanf("%lld", &T);
    while (T--) run();
    return 0;
}