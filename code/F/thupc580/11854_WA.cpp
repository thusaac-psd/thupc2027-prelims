#include<bits/stdc++.h>
using namespace std;
const int inf = 200001;
int t, n, mx, my, zx, zy, z[100][100];
long long a, f, s, l[100][100];
__int128 p2[100], p3[100];
vector<int> q[100][100], an[2], anss[3], op;

void init() {
    cin >> n;
    zx = zy = mx = my = f = s = 0;
    op.clear();
    an[0].clear(); an[1].clear();
    anss[0].clear(); anss[1].clear(); anss[2].clear();
    for (int i = 0; i < 100; i++)
        for (int j = 0; j < 100; j++) {
            q[i][j].clear();
            z[i][j] = l[i][j] = 0;
        }
    for (int i = 1; i <= n; i++) {
        cin >> a;
        int x = 0, y = 0;
        long long ss = 1;
        while (a % 2 == 0) { a /= 2; x++; }
        while (a % 3 == 0) { a /= 3; y++; }
        if (!f) f = a;
        else if (a != f) f = -1;
        l[x][y]++;
        q[x][y].push_back(i);
        while (x--) ss *= 2;
        while (y--) ss *= 3;
        s += ss;
    }
    while (s % 2 == 0) { s /= 2; mx++; }
    while (s % 3 == 0) { s /= 3; my++; }
}

int add(int f, int x, int y, int zz) {
    int a[3] = {x, y, zz};
    sort(a, a + 3);
    op.push_back(f);
    if (f == 2) { an[0].push_back(a[0]); an[1].push_back(a[1]); }
    else { anss[0].push_back(a[0]); anss[1].push_back(a[1]); anss[2].push_back(a[2]); }
    return a[0];
}

signed main() {
    p2[0] = p3[0] = 1;
    for (int i = 1; i < 100; i++) p2[i] = p2[i-1] * 2;
    for (int i = 1; i < 50; i++) p3[i] = p3[i-1] * 3;
    for (int i = 50; i < 100; i++) p3[i] = p3[49];

    cin >> t;
    while (t--) {
        init();
        if (f == -1 || s != 1) { cout << "No" << endl; continue; }
        bool ans = 1;

        for (int i = 0; i < min(mx, my); i++) {
            __int128 ms = -1;
            int k = -1;

            // x 方向
            for (int j = mx; j >= i; j--) {
                if (ms == -1) {
                    if (l[j][i] % 3) {
                        ms = p2[j] * (3 - l[j][i] % 3);
                        k = j;
                    }
                    while (z[j][i] + 2 < (int)q[j][i].size()
                           && z[j][i] < (int)(l[j][i] / 3 * 3)) {
                        q[j][i+1].push_back(add(3, q[j][i][z[j][i]], q[j][i][z[j][i]+1], q[j][i][z[j][i]+2]));
                        z[j][i] += 3;
                    }
                    l[j][i+1] += l[j][i] / 3;
                    l[j][i] %= 3;
                } else {
                    if ((__int128)l[j][i] * p2[j] >= ms) {
                        l[j][i] -= (long long)(ms / p2[j]);
                        ms = -1;
                        long long r = l[j][i] % 3;

                        while (z[j][i] + 1 < (int)q[j][i].size()
                               && z[j][i] < (int)q[j][i].size() - (int)r) {
                            q[j+1][i].push_back(add(2, q[j][i][z[j][i]], q[j][i][z[j][i]+1], inf));
                            z[j][i] += 2;
                        }
                        for (int w = j + 1; w < k; w++) {
                            while (z[w][i] + 1 < (int)q[w][i].size()) {
                                q[w+1][i].push_back(add(2, q[w][i][z[w][i]], q[w][i][z[w][i]+1], inf));
                                z[w][i] += 2;
                            }
                        }

                        l[k][i+1]++;
                        if (z[k][i] + 2 < (int)q[k][i].size()) {
                            q[k][i+1].push_back(add(3, q[k][i][z[k][i]], q[k][i][z[k][i]+1], q[k][i][z[k][i]+2]));
                            z[k][i] += 3;
                        }

                        if (l[j][i] % 3) {
                            ms = p2[j] * (3 - l[j][i] % 3);
                            k = j;
                        }
                        while (z[j][i] + 2 < (int)q[j][i].size()
                               && z[j][i] < (int)(l[j][i] / 3 * 3)) {
                            q[j][i+1].push_back(add(3, q[j][i][z[j][i]], q[j][i][z[j][i]+1], q[j][i][z[j][i]+2]));
                            z[j][i] += 3;
                        }
                        l[j][i+1] += l[j][i] / 3;
                        l[j][i] %= 3;
                    } else {
                        ms -= p2[j] * l[j][i];
                        l[j][i] = 0;
                    }
                }
            }
            if (ms != -1) { ans = 0; break; }

            // y 方向
            ms = -1; k = -1;
            for (int j = my; j >= i; j--) {
                if (ms == -1) {
                    if (l[i][j] % 2) {
                        ms = p3[j] * (2 - l[i][j] % 2);
                        k = j;
                    }
                    while (z[i][j] + 1 < (int)q[i][j].size()
                           && z[i][j] < (int)(l[i][j] / 2 * 2)) {
                        q[i+1][j].push_back(add(2, q[i][j][z[i][j]], q[i][j][z[i][j]+1], inf));
                        z[i][j] += 2;
                    }
                    l[i+1][j] += l[i][j] / 2;
                    l[i][j] %= 2;
                } else {
                    if ((__int128)l[i][j] * p3[j] >= ms) {
                        l[i][j] -= (long long)(ms / p3[j]);
                        ms = -1;
                        long long r = l[i][j] % 2;

                        while (z[i][j] + 2 < (int)q[i][j].size()
                               && z[i][j] < (int)q[i][j].size() - (int)r) {
                            q[i][j+1].push_back(add(3, q[i][j][z[i][j]], q[i][j][z[i][j]+1], q[i][j][z[i][j]+2]));
                            z[i][j] += 3;
                        }
                        for (int w = j + 1; w < k; w++) {
                            while (z[i][w] + 2 < (int)q[i][w].size()) {
                                q[i][w+1].push_back(add(3, q[i][w][z[i][w]], q[i][w][z[i][w]+1], q[i][w][z[i][w]+2]));
                                z[i][w] += 3;
                            }
                        }

                        l[i+1][k]++;
                        if (z[i][k] + 1 < (int)q[i][k].size()) {
                            q[i+1][k].push_back(add(2, q[i][k][z[i][k]], q[i][k][z[i][k]+1], inf));
                            z[i][k] += 2;
                        }

                        if (l[i][j] % 2) {
                            ms = p3[j] * (2 - l[i][j] % 2);
                            k = j;
                        }
                        while (z[i][j] + 1 < (int)q[i][j].size()
                               && z[i][j] < (int)(l[i][j] / 2 * 2)) {
                            q[i+1][j].push_back(add(2, q[i][j][z[i][j]], q[i][j][z[i][j]+1], inf));
                            z[i][j] += 2;
                        }
                        l[i+1][j] += l[i][j] / 2;
                        l[i][j] %= 2;
                    } else {
                        ms -= p3[j] * l[i][j];
                        l[i][j] = 0;
                    }
                }
            }
            if (ms != -1 || l[i][i] % 6) { ans = 0; break; }

            l[i+1][i+1] += l[i][i] / 6;
            while (z[i][i] + 1 < (int)q[i][i].size()) {
                q[i+1][i].push_back(add(2, q[i][i][z[i][i]], q[i][i][z[i][i]+1], inf));
                z[i][i] += 2;
            }
            while (z[i+1][i] + 2 < (int)q[i+1][i].size()) {
                q[i+1][i+1].push_back(add(3, q[i+1][i][z[i+1][i]], q[i+1][i][z[i+1][i]+1], q[i+1][i][z[i+1][i]+2]));
                z[i+1][i] += 3;
            }
        }

        if (mx < my) {
            for (int i = mx; i < my; i++) {
                if (l[mx][i] % 3) { ans = 0; break; }
                l[mx][i+1] += l[mx][i] / 3;
                while (z[mx][i] + 2 < (int)q[mx][i].size()) {
                    q[mx][i+1].push_back(add(3, q[mx][i][z[mx][i]], q[mx][i][z[mx][i]+1], q[mx][i][z[mx][i]+2]));
                    z[mx][i] += 3;
                }
            }
        } else if (my < mx) {
            for (int i = my; i < mx; i++) {
                if (l[i][my] % 2) { ans = 0; break; }
                l[i+1][my] += l[i][my] / 2;
                while (z[i][my] + 1 < (int)q[i][my].size()) {
                    q[i+1][my].push_back(add(2, q[i][my][z[i][my]], q[i][my][z[i][my]+1], inf));
                    z[i][my] += 2;
                }
            }
        }

        if (ans) {
            cout << "Yes" << endl;
            for (int i = 0; i < (int)op.size(); i++) {
                cout << op[i] << " ";
                if (op[i] == 2) {
                    cout << an[0][zx] << " " << an[1][zx];
                    zx++;
                } else {
                    cout << anss[0][zy] << " " << anss[1][zy] << " " << anss[2][zy];
                    zy++;
                }
                cout << endl;
            }
        } else {
            cout << "No" << endl;
        }
    }
    return 0;
}