#include<bits/stdc++.h>
using namespace std;
#define int long long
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
    return b ? gcd(b,a % b) : a;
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
    int d1 = x(4) - x(1),d2 = y(4) - y(1);
    // a * (x1 + x2) = d1,b * (y1 + y2) = d2
    int x1 = x(2) - x(1),y1 = y(2) - y(1);
    int x2 = x(3) - x(1),y2 = y(3) - y(1);
    return d1 % ((x1 + x2)) == 0 && d2 % ((y1 + y2)) == 0 && (d1 / (x1 + x2) + d2 / (y1 + y2)) % 2 == 0;
}
signed main() {
    T = read();
    while (T--) {
        cout << (solve() ? "Yes" : "No") << "\n";
    }
    return 0;
}