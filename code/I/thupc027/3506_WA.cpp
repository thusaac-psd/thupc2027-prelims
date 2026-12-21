#include <cstdio>

int read() {
    int num = 0;
    char c = getchar(), f = 1;
    while (c < '0' || c > '9') {
        f = c ^ '-', c = getchar();
    }
    while (c >= '0' && c <= '9') {
        num = num * 10 + (c & 15), c = getchar();
    }
    return (f ? num : -num);
}

int pos[3][2], tgt[3][2], f[3][2];

void init() {
    pos[0][0] = read(), pos[0][1] = read(), pos[1][0] = read(), pos[1][1] = read(), pos[2][0] = read(), pos[2][1] = read();
    tgt[0][0] = read(), tgt[0][1] = read(), tgt[1][0] = read(), tgt[1][1] = read(), tgt[2][0] = read(), tgt[2][1] = read();
    return;
}

int abs(int x) {
    return ((x > 0) ? x : -x);
}

void calculate() {
    int ux = pos[1][0] - pos[0][0], uy = pos[1][1] - pos[0][1], vx = pos[2][0] - pos[0][0], vy = pos[2][1] - pos[0][1];
    for (int i = 0; i < 3; i ++) {
        int dx = tgt[i][0] - pos[0][0], dy = tgt[i][1] - pos[0][1];
        if ((1ll * dx * vy - 1ll * dy * vx) % (1ll * ux * vy - 1ll * uy * vx)) {
            printf("No\n");
            return;
        }
        if ((1ll * dx * uy - 1ll * dy * ux) % (1ll * uy * vx - 1ll * ux * vy)) {
            printf("No\n");
            return;
        }
        f[i][0] = (1ll * dx * vy - 1ll * dy * vx) / (1ll * ux * vy - 1ll * uy * vx);
        f[i][1] = (1ll * dx * uy - 1ll * dy * ux) / (1ll * uy * vx - 1ll * ux * vy);
    }
    if (((f[0][0] - f[0][1]) % 3 + 3) % 3) {
        printf("No\n");
        return;
    }
    if (((f[1][0] - f[1][1]) % 3 + 5) % 3) {
        printf("No\n");
        return;
    }
    if (((f[2][0] - f[2][1]) % 3 + 4) % 3) {
        printf("No\n");
        return;
    }
    bool p = 0, q = 0;
    for (int i = 0; i < 3; i ++) {
        for (int j = i + 1; j < 3; j ++) {
            if (f[i][0] == f[j][0] && abs(f[i][1] - f[j][1]) == 1) {
                p = 1;
            }
            if (f[i][1] == f[j][1] && abs(f[i][0] - f[j][0]) == 1) {
                q = 1;
            }
        }
    }
    printf((p && q) ? "Yes\n" : "No\n");
    return;
}

void solve() {
    int T = read();
    while (T --) {
        init(), calculate();
    }
    return;
}

int main() {
    solve();
    return 0;
}