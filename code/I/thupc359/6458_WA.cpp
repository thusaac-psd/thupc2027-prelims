#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ctz __builtin_ctzll
#define clz __builtin_clzll
#ifdef _WIN32
    #define getchar _getchar_nolock
#else
    #define getchar getchar_unlocked
#endif
inline int read() {
    int x=0,f=1;char chr=getchar();
    while (chr<'0'||'9'<chr){if(chr=='-')f=-f;chr=getchar();}
    while ('0'<=chr&&chr<='9'){x=x*10+chr-'0';chr=getchar();}
    return x*f;
}
int T;
struct Node {
    int x,y;
    #define x(i) a[i].x
    #define y(i) a[i].y
    Node(int _x = 0,int _y = 0) {
        this->x = _x;
        this->y = _y;
    }
} a[7];
Node operator-(const Node &a,const Node &b) {
    return Node(a.x - b.x,a.y - b.y);
}
Node operator+(const Node &a,const Node &b) {
    return Node(a.x + b.x,a.y + b.y);
}
bool operator==(const Node &a,const Node &b) {
    return a.x == b.x && a.y == b.y;
}
ostream& operator<<(ostream &os,const Node &a) {
    os << "{" << a.x << "," << a.y << "}";
    return os;
}
int gcd(int a,int b) {
    if (!a | !b) return a | b;
    int az = ctz(a),bz = ctz(b);
    int z = min(az,bz);
    a >>= az,b >>= bz;
    while (a != b) {
        int diff = b - a;
        az = ctz(diff);
        b = min(a,b),a = abs(diff) >> az;
    }
    return a << z;
}
int exgcd(int a,int b,int &x,int &y) {
    if (b == 0) {
        x = 1,y = 0;
        return a;
    }
    int d = exgcd(b,a % b,x,y);
    swap(x,y);
    y = y - a / b * x;
    return d;
}

bool solve() {
    x(1) = read(),y(1) = read(),x(2) = read(),y(2) = read(),x(3) = read(),y(3) = read();
    x(4) = read(),y(4) = read(),x(5) = read(),y(5) = read(),x(6) = read(),y(6) = read();
    if (a[1] - a[2] == a[4] - a[5] && a[2] - a[3] == a[5] - a[6] && a[3] - a[1] == a[6] - a[4]) {
        
    }
    else if (a[1] - a[2] == a[6] - a[4] && a[2] - a[3] == a[5] - a[6] && a[3] - a[1] == a[4] - a[5]) {
        a[1] = a[2] + a[3] - a[1];
    }
    else if (a[1] - a[2] == a[5] - a[6] && a[2] - a[3] == a[4] - a[5] && a[3] - a[1] == a[6] - a[4]) {
        a[2] = a[1] + a[3] - a[2];
    }
    else if (a[1] - a[2] == a[4] - a[5] && a[2] - a[3] == a[6] - a[4] && a[3] - a[1] == a[5] - a[6]) {
        a[3] = a[1] + a[2] - a[3];
    }
    else {
        return false;
    }
    // cout << "a = " << a[1] << a[2] << a[3] << a[4] << a[5] << a[6] << "\n";
    int c1 = x(4) - x(1),c2 = y(4) - y(1);
    // a1 * x + a2 * y = c1,b1 * x + b2 * y = c2
    int a1 = x(2) - x(1),b1 = y(2) - y(1);
    int a2 = x(3) - x(1),b2 = y(3) - y(1);
    int d1 = __gcd(a1,a2);
    if (c1 % d1) return false;
    int x,y;
    int kkk = exgcd(a1,a2,x,y);
    if(kkk<0)kkk = -kkk,x = -x,y = -y;
    int mul = c1/d1;
    x*=mul,y*=mul;
    c2 -= x * b1 + y * b2;
    int val = a2 / d1 * b1 - a1 / d1 * b2;
    if (c2 % val) return false;
    int k = c2 / val;
    x = c1 / d1 * x + k * a2 / d1,y = c1 / d1 * y - k * a1 / d1;
    return (x + y) % 2 == 0;
}
signed main() {
    T = read();
    while (T--) {
        cout << (solve() ? "Yes" : "No") << "\n";
    }
    return 0;
}