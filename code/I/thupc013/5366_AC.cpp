#include <bits/stdc++.h>
#define int long long
char *p1, *p2, buf[100000];
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++)
using namespace std;

template <typename T> void read(T &x) {
    x = 0; int f = 1; char ch = getchar();
    while (!isdigit(ch)) f = (ch == '-') ? -1 : f, ch = getchar();
    while (isdigit(ch)) x = x * 10 + (ch & 15), ch = getchar(); x *= f;
}
template <typename T> void write(T x) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[40], top(0);
    do Stack[++top] = x % 10; while (x /= 10);
    while (top) putchar(Stack[top--] | 48);
    putchar('\n');
}

struct node {
    int x, y;
    void readin() { read(x), read(y); }
} a[3], b[3];

bool chk(int x, int y, int dx1, int dy1, int dx2, int dy2) {
    // int x = _.x - a[0].x, y = _.y - a[0].y;
    // int dx1 = a[0].x - a[1].x, dy1 = a[0].y - a[1].y;
    // int dx2 = a[1].x - a[2].x, dy2 = a[1].y - a[2].y;
    // printf("%d %d %d %d %d %d\n", x, y, dx1, dy1, dx2, dy2);
    // dx1 * a + dx2 * b = x   -->  dx1 * dy1 * a + dx2 * dy1 * b = x * dy1
    // dy1 * a + dy2 * b = y   -->  dx1 * dy1 * a + dy2 * dx1 * b = y * dx1
    int rb = x * dy1 - y * dx1, lb = dx2 * dy1 - dy2 * dx1;
    if (rb && lb && (rb % lb != 0)) return false;
    if (rb && !lb) return false;
    // dx1 * a + dx2 * b = x   -->  dx1 * dy2 * a + dx2 * dy2 * b = x * dy2
    // dy1 * a + dy2 * b = y   -->  dx2 * dy1 * a + dy2 * dx2 * b = y * dx2
    int ra = x * dy2 - y * dx2, la = dx1 * dy2 - dx2 * dy1;
    if (ra && la && (ra % la != 0)) return false;
    if (ra && !la) return false;
    return true;
}

node dis[3];

bool chk2() {
    for (int i = 0; i < 3; i++) {
        dis[i].x = a[(i + 1) % 3].x - a[i].x;
        dis[i].y = a[(i + 1) % 3].y - a[i].y;
        // printf("(%d, %d)\n", dis[i].x, dis[i].y);
    }
    for (int i = 0; i < 3; i++) {
        // printf("(%d, %d)\n", b[(i + 1) % 3].x - b[i].x, b[(i + 1) % 3].y - b[i].y);
        // fl &= (b[(i + 1) % 3].x - b[i].x == dis[(st + i) % 3].x);
        // fl &= (b[(i + 1) % 3].y - b[i].y == dis[(st + i) % 3].y);
    }
    for (int st = 0; st < 3; st++) {
        bool fl = 1;
        for (int i = 0; i < 3; i++) {
            fl &= (b[(i + 1) % 3].x - b[i].x == dis[(st + i) % 3].x);
            fl &= (b[(i + 1) % 3].y - b[i].y == dis[(st + i) % 3].y);
        }
        if (fl) return true;
        fl = 1;
        for (int i = 0; i < 3; i++) {
            fl &= (b[(i + 1) % 3].x - b[i].x == -dis[(st + i) % 3].x);
            fl &= (b[(i + 1) % 3].y - b[i].y == -dis[(st + i) % 3].y);
        }
        if (fl) return true;
    }
    for (int st = 0; st < 3; st++) {
        bool fl = 1;
        for (int i = 0; i < 3; i++) {
            fl &= (b[(i + 1) % 3].x - b[i].x == dis[(st + 3 - i) % 3].x);
            fl &= (b[(i + 1) % 3].y - b[i].y == dis[(st + 3 - i) % 3].y);
        }
        if (fl) return true;
        fl = 1;
        for (int i = 0; i < 3; i++) {
            fl &= (b[(i + 1) % 3].x - b[i].x == -dis[(st + 3 - i) % 3].x);
            fl &= (b[(i + 1) % 3].y - b[i].y == -dis[(st + 3 - i) % 3].y);
        }
        if (fl) return true;
    }
    return false;
}

void solve() {
    for (int i = 0; i < 3; i++) a[i].readin();
    for (int i = 0; i < 3; i++) b[i].readin();
    int dx1 = a[0].x + a[1].x - 2 * a[2].x, dy1 = a[0].y + a[1].y - 2 * a[2].y;
    int dx2 = a[1].x + a[2].x - 2 * a[0].x, dy2 = a[1].y + a[2].y - 2 * a[0].y;
    for (int i = 0; i < 3; i++) {
        int x = b[i].x - a[i].x, y = b[i].y - a[i].y;
        if (!chk(x, y, dx1, dy1, dx2, dy2)) return void(puts("No"));
    }
    if (!chk2()) return void(puts("No"));
    puts("Yes");
}

signed main() {
    int T; read(T);
    while (T--) solve();
    return 0;
}