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
        int x = 0, c = G;
        while (!isdigit(c)) c = G;
        while (isdigit(c)) x = x * 10 + (c & 15), c = G;
        return x;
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

int main()
{
    puts("Mirror");

    IO::flush();
    return 0;
}