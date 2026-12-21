#include <bits/stdc++.h>
using namespace std;

namespace IO
{
    constexpr int S = 1 << 20;
    char b1[S], *p1, *p2;
    char b2[S], *p3 = b2;
    
    #define G (p1 == p2 && (p2 = (p1 = b1) + fread(b1, 1, S, stdin)), *p1 ++)
    #define P (p3 == b2 + S && (p3 = b2, fwrite(b2, S, 1, stdout)), *p3 ++)

    int R()
    {
        int x = 0, c = G, f = 0;
        while (!isdigit(c)) f |= c == '-', c = G;
        while (isdigit(c)) x = x * 10 + (c & 15), c = G;
        return f ? -x : x;
    }

    void W(int x)
    {
        static char stk[10]; int top = 0;
        do stk[top ++] = x % 10 | '0', x /= 10; while (x);
        while (top --) P = stk[top];
        P = '\n';
    }

    void flush() {fwrite(b2, p3 - b2, 1, stdout), p3 = b2;}

    #undef G
    #undef P
}
using IO::R;
using IO::W;

using LL = long long;
using PLL = pair <LL, LL>;
#define fir first
#define sec second

PLL operator+(PLL a, PLL b) {return {a.fir + b.fir, a.sec + b.sec};}
PLL operator-(PLL a, PLL b) {return {a.fir - b.fir, a.sec - b.sec};}
LL operator*(PLL a, PLL b) {return a.fir * b.sec - a.sec * b.fir;}

LL exgcd(LL a, LL b, LL &x, LL &y)
{
    if (!b) return x = 1, y = 0, a;
    LL d = exgcd(b, a % b, x, y);
    tie(x, y) = make_pair(y, x - (a / b) * y);
    return d;
}

int check(auto p, auto q)
{
    sort(q.begin(), q.end());
    q[1].fir = q[1].fir - q[0].fir, q[2].fir = q[2].fir - q[0].fir;
    if (q[1].fir != p[1].fir || q[2].fir != p[2].fir) return 0;
    if ((q[1].sec - q[0].sec + 3) % 3 != (p[1].sec - p[0].sec + 3) % 3) return 0;

    LL d = q[1].fir * q[2].fir;
    if (!d) return 0;
    LL x = q[0].fir * q[2].fir, y = q[1].fir * q[0].fir;
    if (x % d || y % d) return 0; x = x / d % 3, y = y / d % 3;
    return ((p[0].sec + (p[1].sec - p[0].sec) % 3 * x + (p[2].sec - p[0].sec) % 3 * y) % 3 + 3) % 3 == q[0].sec;
}

int solve()
{
    vector <pair <PLL, int>> p(3), q(3);
    for (int i = 0; i < 3; i ++) p[i].fir = {R(), R()}, p[i].sec = i;
    for (int i = 0; i < 3; i ++) q[i].fir = {R(), R()}, q[i].sec = i;

    sort(p.begin(), p.end());
    p[1].fir = p[1].fir - p[0].fir, p[2].fir = p[2].fir - p[0].fir;
    q[1].fir = q[1].fir - p[0].fir, q[2].fir = q[2].fir - p[0].fir;
    q[0].fir = q[0].fir - p[0].fir;
    if (check(p, q)) return 1;
    q[0].fir = q[1].fir + q[2].fir - q[0].fir;
    if (check(p, q)) return 1;
    return 0;
}

int main()
{
    for (int T = R(); T --> 0; )
        puts(solve() ? "Yes" : "No");

    IO::flush();
    return 0;
}