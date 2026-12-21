#include <cstdio>
#include <cctype>
#include <algorithm>
using namespace std;

inline int read()
{
    int x = 0; char c; bool f = false;
    while(!isdigit(c = getchar()))
        if(c == '-') f = true;
    do{
        x = (x << 1) + (x << 3) + (c ^ 48);
    }while(isdigit(c = getchar()));
    return f ? -x : x;
}

int top = 0, stk[20];
inline void write(int x)
{
    if(x < 0) putchar('-'), x = -x;
    do{
        stk[++top] = x % 10;
        x /= 10;
    }while(x);
    for(register int i = top; i; --i)
        putchar(stk[i] | 48);
    top = 0; return ;
}

inline void write(int x, char c)
{
    write(x);
    putchar(c);
    return ;
}

inline void yes()
{
    printf("Yes\n");
    return ;
}

inline void no()
{
    printf("No\n");
    return ;
}

int t;
long long xa, ya, xb, yb, xc, yc;
long long xd, yd, xe, ye, xf, yf;
long long x12, y12, x13, y13, x23, y23;
long long x45, y45, x46, y46, x56, y56;
long long px[4], py[4];

inline bool calc(int del)
{
    long long p[4] = {0, 1, 2, 3};
    long long sx[4], sy[4];
    for(register int i = 1; i <= 6; ++i)
    {
        for(register int j = 1; j <= 3; ++j)
        {
            sx[j] = px[p[j]];
            sy[j] = py[p[j]];
        }
        if(i == 2 || i == 3 || i == 6)
        {
            next_permutation(p + 1, p + 4);
            continue;
        }
        x45 = sx[2] - sx[1]; y45 = sy[2] - sy[1];
        x46 = sx[3] - sx[1]; y46 = sy[3] - sy[1];
        x56 = sx[3] - sx[2]; y56 = sy[3] - sy[2];
        if(x12 == x45 && y12 == y45 && x13 == x46 && y13 == y46 && x23 == x56 && y23 == y56)
        {
            // printf("i = %d\n", i);
            long long numn = y12 * (sx[1] - xa) - x12 * (sy[1] - ya);
            long long domn = y12 * x13 - x12 * y13;
            if(numn % domn == 0)
            {
                long long n = numn / domn;
                if(x12)
                {
                    long long numm = sx[1] - xa - n * x13;
                    long long domm = x12;
                    if(numm % domm == 0)
                    {
                        long long m = numm / domm;
                        long long sum = ((n % 3 + 3) % 3 - (m % 3 + 3) % 3 + 6) % 3;
                        // printf("n = %d, m = %d, sum = %d\n", n, m, sum);
                        // if(!del) sum = (3 - del) % 3;
                        if(i == 1 && sum % 3 == 0) return true;
                        if(i == 4 && sum % 3 == 2) return true;
                        if(i == 5 && sum % 3 == 1) return true;
                    }
                }
                else
                {
                    long long numm = sy[1] - ya - n * y13;
                    long long domm = y12;
                    if(numm % domm == 0)
                    {
                        long long m = numm / domm;
                        long long sum = ((n % 3 + 3) % 3 - (m % 3 + 3) % 3 + 6) % 3;
                        // printf("n = %d, m = %d, sum = %d\n", n, m, sum);
                        // if(!del) sum = (3 - del) % 3;
                        if(i == 1 && sum % 3 == 0) return true;
                        if(i == 4 && sum % 3 == 2) return true;
                        if(i == 5 && sum % 3 == 1) return true;
                    }
                }
            }
        }
        next_permutation(p + 1, p + 4);
    }
    return false;
}

inline void solve()
{
    xa = read(); ya = read(); xb = read();
    yb = read(); xc = read(); yc = read();
    px[1] = xd = read();
    py[1] = yd = read();
    px[2] = xe = read();
    py[2] = ye = read();
    px[3] = xf = read();
    py[3] = yf = read();
    x12 = xb - xa; y12 = yb - ya;
    x13 = xc - xa; y13 = yc - ya;
    x23 = xc - xb; y23 = yc - yb;
    if(calc((x12 * y13 - x13 * y12) > 0))
    {
        yes();
        return ;
    }
    
    xa = xb + xc - xa; ya = yb + yc - ya;
    x12 = xb - xa; y12 = yb - ya;
    x13 = xc - xa; y13 = yc - ya;
    x23 = xc - xb; y23 = yc - yb;
    if(calc((x12 * y13 - x13 * y12) > 0))
    {
        yes();
        return ;
    }

    no();
    return ;
}

int main()
{
    t = read();
    while(t--) solve();
    return 0;
}
/*
100
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
0 0 1 0 2 1
3 1 4 1 5 2

0 0 1 0 2 1
3 1 1 0 2 1

3 1 2 1 2 0
3 1 4 1 5 2

3 1 1 0 2 1
3 1 4 1 2 0
*/