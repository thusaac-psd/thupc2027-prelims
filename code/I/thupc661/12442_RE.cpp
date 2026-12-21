#include <bits/stdc++.h>
#define ep for(int x = 1; x <= 3; ++x)
using namespace std;
namespace io{using ll=long long;using ull=unsigned long long;
    ll read(){ll i=0,s=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')s=-1;c=getchar();}
    while(c>='0'&&c<='9')i=(i<<1)+(i<<3)+(c^48),c=getchar();return i*s;}
    void write(ll i){ull u;char s[20];int n=0;if(i<0)putchar('-'),u=(ull)(-(i+1))+1ull;else u=i;
    do{s[n++]=u%10+'0',u/=10;}while(u);while(n)putchar(s[--n]);}
}
using io::read; using io::write;
#define ll __int128
#define li long long
#define mtch(p1, p2, p3, q1, q2, q3) ((p2 - p1) == (q2 - q1) && (p3 - p1) == (q3 - q1))
ll lllabs(ll i) {return i > 0 ? i : -i;}
struct pos
{
    ll x, y;
    void rp() {x = read(), y = read();}
    // void out() {printf("(%lld, %lld)", (li)x, (li)y);}
    pos operator+(const pos &p2) const {return (pos){x + p2.x, y + p2.y};}
    pos operator-(const pos &p2) const {return (pos){x - p2.x, y - p2.y};}
    pos operator*(ll i) const {return (pos){x * i, y * i};}
    bool operator==(const pos &p2) const {return x == p2.x && y == p2.y;}
}p[4], q[4];
struct ln
{
    ll a, b, c, T;
    pos stp, nxt;
    bool cont(pos p) {return a * p.x + b * p.y == c;}
    bool cont_m(pos p) {return lllabs(a * p.x + b * p.y - c) % llabs(T) == 0;}
    pos getproj(pos p)
    {
        return p - nxt * ((a * p.x + b * p.y - c) / T);
    }
    ll count(pos st, pos p)
    {
        return (getproj(p).x - st.x) / nxt.x;
    }
    // bool cont_m(pos p)
    // {
    //     // out();
    //     // printf("  cont_m(%lld, %lld): %d\n", (li)p.x, (li)p.y, lllabs(a * p.x + b * p.y - c) % T == 0);
    //     return lllabs(a * p.x + b * p.y - c) % T == 0;
    // }
    // void out() {printf("line : %lldx + %lldy = %lld (+ %lldk)\n", (li)a, (li)b, (li)c, (li)T);}
}l[4][3];
int T;
inline void mov(pos &p, const pos &q1, const pos &q2)
{
    p = q1 + q2 - p;
}
inline pos getmov(const pos &p, const pos &q1, const pos &q2)
{
    return q1 + q2 - p;
}
ln calcl(pos p1, pos p2, pos p3)
{
    // printf("calcl "); p1.out(), p2.out(), p3.out(); putchar('\n');
    ll a = p2.y + p3.y - 2 * p1.y, b = -(p2.x + p3.x - 2 * p1.x), c = a * p1.x + b * p1.y;
    pos q1 = p1, q2 = p2, q3 = p3;
    mov(q1, q2, q3), mov(q2, q1, q3), mov(q1, q2, q3);
    ll c2 = a * q1.x + b * q1.y;
    ln res = {a, b, c, c2 - c, getmov(p1, p2, p3) - p1, q1 - p1};
    return res;
}
void solve()
{
    ep p[x].rp(); ep q[x].rp();
    ep {
        int i = x == 1 ? 2 : 1, j = i ^ x;
        l[x][1] = calcl(p[x], p[i], p[j]), l[x][2] = calcl(p[x], getmov(p[i], p[x], p[j]), p[j]);
        // printf("%d %d: ", x, 1); l[x][1].out();
        // printf("%d %d: ", x, 2); l[x][2].out();
    }
    bool flag = 1, flag2 = 1;
    ep {
        if(!l[x][1].cont_m(q[x]) || !l[x][2].cont_m(q[x]))
        {
            flag = 0;
            break;
        }
    }
    flag2 = l[1][1].count(p[1], q[1]) & 1;
    pos revp = getmov(p[1], p[2], p[3]);
    // printf("%d %d\n", mtch(p[1], p[2], p[3], q[1], q[2], q[3]), mtch(revp, p[2], p[3], q[1], q[2], q[3]));
    // if(!mtch(p[1], p[2], p[3], q[1], q[2], q[3]) && 
    //     !mtch(revp, p[2], p[3], q[1], q[2], q[3])) flag = 0;
    if(!flag2)
    {
        if(!mtch(p[1], p[2], p[3], q[1], q[2], q[3])) flag = 0;
    }
    else if(!mtch(revp, p[2], p[3], q[1], q[2], q[3])) flag = 0;
    printf(flag ? "Yes\n" : "No\n");
}
int main()
{
    T = read();
    while(T--) solve();
    return 0;
}