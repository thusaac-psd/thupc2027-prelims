#include<vector>//{{{
#include<iostream>
#include<algorithm>
#define F for
#define W while
#define fi first
#define se second
#define fv inline void
#define eb emplace_back
#define fn inline static
#ifdef _WIN32
#define gc _getchar_nolock
#else
#define gc getchar_unlocked
#endif
#define mset __builtin_memset
#define mcpy __builtin_memcpy
#define mmov __builtin_memmove
#define U(i,a,b) F(int i=(a);i<(int)(b);++i)
#define L(i,a,b) F(int i=(a);i<=(int)(b);++i)
#define R(i,a,b) F(int i=(a);i>=(int)(b);--i)
using u8=unsigned char;using u16=unsigned short;using u32=unsigned;using u64=unsigned long long;using u128=__uint128_t;using i8=char;using i16=short;using i64=long long;using i128=__int128_t;template<typename T=u32>fn T ur(){u32 c;W(!__builtin_isdigit(c=gc()));T r=c&15;W(__builtin_isdigit(c=gc()))r=(r<<3)+(r<<1)+(c&15);return r;}template<typename T=int>fn T sr(){u32 c;bool x=false;W(!__builtin_isdigit(c=gc()))x=c=='-';T r=c&15;W(__builtin_isdigit(c=gc()))r=(r<<3)+(r<<1)+(c&15);return x?-r:r;}using std::vector;using vi=vector<int>;using vu=vector<u32>;using str=std::string;using pi=std::pair<int,int>;using pu=std::pair<u32,u32>;template<typename T,typename... A>fv uhi(T&x,A&&...v){x=std::max(x,T{v...});} template<typename T,typename... A>fv ulo(T&x,A&&...v){x=std::min(x,T{v...});}
#if 0
constexpr u32 mod=1e9+7;fv dec(u32&x){if(x>=mod)x-=mod;}fv inc(u32&x){if((int)x<0)x+=mod;}fn u32 qpw(u32 x,u32 e){u32 r=e&1?x:1;W(e>>=1){x=(u64)x*x%mod;if(e&1)r=(u64)r*x%mod;}return r;}fv add(u32&x,u64 v){x=(x+v)%mod;}
#endif//}}}
fv slv();int main(){//freopen(".in","r",stdin),freopen(".out","w",stdout);
int t=ur();W(t--)slv();return 0;}
constexpr i64 invalid = 1e18;
using ld=__float128;
bool zero(ld f) { return __builtin_fabsl(f) < 1e-3l; }
bool eq(ld a, ld b) { return zero(a - b); }
fn std::pair<ld, ld> calc(ld a, ld b, ld c, ld d, ld e, ld f) {
  ld _ = a * d - b * c;
  // std::cerr.precision(0);
  // std::cerr << std::fixed << ' ' << a1 << ' ' << b2 << ' ' << a2 << ' ' << b1 << '\n';
  ld p = (d * e - b * f) / _, q = (a * f - c * e) / _;
  return { p, q };
}
struct DPoint {
  ld x, y;
  DPoint operator + (const DPoint &a) const { return {x+a.x,y+a.y}; }
  DPoint operator - (const DPoint &a) const { return {x-a.x,y-a.y}; }
  DPoint operator * (ld a) const { return {x*a,y*a}; }
  bool eq(DPoint a) const { return ::eq(x,a.x) && ::eq(y,a.y); }
  std::pair<ld, ld> factor(DPoint a, DPoint b) {
    // ld h = a.x * b.y - a.y * b.x; ld p = x * b.y - y * a.y, q = -x * b.x + y * a.x; p /= h, q /= h; std::cerr << (a*p+b*q).x << ' ' << x << ',' << (a*p+b*q).y << ' ' << y << '\n';
    auto [p,q] = calc(a.x,b.x,a.y,b.y,x,y);
    return {p,q};
    //std::cerr << (double)p << ' ' << (double)q << '\n'; std::cerr << (double)(a*p+b*q).x << ' ' << (double)x << '\n'; std::cerr << eq(a*p+b*q);
    bool rev = 0;
    if (zero(b.x)) std::swap(a, b), rev = 1;
    DPoint na = a - b * (a.x / b.x), nb = b - na * (b.y / na.y);
    ld ry = x / nb.x, rx = y / na.y;
    rx -= ry * (b.y / na.y), ry -= rx * (a.x / b.x);
    // std::cerr << eq(a*rx+b*ry) << '\n';
    if (rev) std::swap(rx,ry);
    return {__builtin_roundl(rx),__builtin_roundl(ry)};
  }
};
struct Point {
  i128 x, y;
  fv read() { x = sr(), y = sr(); }
  Point operator + (const Point &a) const { return {x+a.x,y+a.y}; }
  Point operator - (const Point &a) const { return {x-a.x,y-a.y}; }
  Point operator - () const { return {-x,-y}; }
  Point operator * (i64 a) const { return {x*a,y*a}; }
  bool operator == (const Point &a) const { return a.x==x&&a.y==y; }
  bool operator != (const Point &a) const { return a.x!=x||a.y!=y; }
  DPoint val() const { return {x,y}; }
  bool chk(Point x, Point y) {
    auto t = val().factor(x.val(),y.val());
    if (__builtin_fabsl(t.fi) > invalid || __builtin_fabsl(t.se) > invalid) return 0;
    // std::cerr << t.fi << ' ' << t.se << ' ', x.pt(), y.pt(), std::cerr << '\n';
    return (x * t.fi + y * t.se == *this && ((i64)t.fi - (i64)t.se) % 3 == 0);
  }
  fv pt() const { std::cout << (int)x << ',' << (int)y << ' '; }
};
fv slv() {
  Point a[6], *b = a + 3;
  U(i, 0, 6) a[i].read();
auto chk = [&]() -> bool {
  Point x = a[1] - a[0], y = a[2] - a[0];
  Point p = b[0] - a[0], q = b[1] - a[0], r = b[2] - a[0];
  if (!p.chk(x,y)) return 0;
  // std::cerr << (o & 1) << '\n'; x.pt(), y.pt(), p.pt(), q.pt(), r.pt(), exit(0);
  auto in = [&](std::pair<Point,Point> x, vector<std::pair<Point,Point> > o) { F(auto t : o) if (t == x) return 1; return 0; };
  return in({q-p,r-p},{{x,y},{x,-y+x},{-y,-y+x},{-y,-x},{-x+y,-x},{-x+y,y}});
  // return in(q - p, {x,-y,
};
  // std::cerr << chk(), exit(0);
  // bool fg = chk();
  // a[0] = a[1] + a[2] - a[0];
  // fg |= chk();
  // std::cout << (fg?"Yes\n":"No\n");
  std::cout << (chk()?"Yes\n":"No\n");
}
