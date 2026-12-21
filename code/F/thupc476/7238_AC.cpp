#include <bits/stdc++.h>
using namespace std;

constexpr int N = 200024, L2 = 64, L3 = 40;
typedef unsigned long long ull;

int T, n, cnt[L2][L3];
ull a[N];
vector<int> rc[L2], cd[L2][L3];

ull gcd(ull x, ull y) {
    while (y) {
        x %= y;
        swap(x, y);
    }
    return x;
}

pair<int, int> ex(ull x) {
    int c2 = __builtin_ctzll(x);
    x >>= c2;
    int c3 = 0;
    while (x != 1) {
        if (x % 3) return {-1, -1};
        c3++, x /= 3;
    }
    return {c2, c3};
}

int M2(int x) { return x & 1; }
int M3(int x) { (x %= 3) < 0 && (x += 3); return x; }
int D2(int x) { return (x + M2(x)) >> 1; }
int D3(int x) { return (x - M3(x)) / 3 + !!M3(x); }

int pop(int x, int y) {
    int z = cd[x][y].back();
    cd[x][y].pop_back();
    return z;
}

void work() {
    ull sum = 0;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        sum += a[i];
    }
    ull g = a[1];
    for (int i = 2; i <= n; i++) g = gcd(g, a[i]);
    auto[nx, ny] = ex(sum / g);
    if (nx == -1) {
        cout << "No\n";
        return;
    }
    for (int i = 0; i <= nx; i++) {
        rc[i].clear();
        for (int j = 0; j <= ny; j++) {
            cnt[i][j] = 0;
            cd[i][j].clear();
        }
    }
    for (int i = 1; i <= n; i++) {
        auto[x, y] = ex(a[i] / g);
        if (x == -1) {
            cout << "No\n";
            return;
        }
        cnt[x][y]++, cd[x][y].push_back(i);
    }
    cnt[nx][ny] = -1;
    int aops = 0;
    for (int i = nx; i >= 0; i--) {
        for (int j = 0; j <= ny; j++) {
            int in = 0, ex = 0;
            if (cnt[i][j] >= 0) ex = D3(cnt[i][j]), in = ex * 3 - cnt[i][j];
            else in = -cnt[i][j];
            if (i == 0 && in || j == ny && ex) {
                cout << "No\n";
                return;
            }
            for (int k = 0; k < in; k++) rc[i].push_back(-j - 1);
            for (int k = 0; k < ex; k++) rc[i].push_back(j);
            if (in) cnt[i - 1][j] -= in << 1;
            if (ex) cnt[i][j + 1] += ex;
            aops += in + ex;
        }
    }
    cout << "Yes\n" << aops << '\n';
    for (int i = 0; i <= nx; i++) {
        for (int x : rc[i]) {
            if (x < 0) {
                int j = -x - 1;
                int a = pop(i - 1, j), b = pop(i - 1, j);
                cout << "2 " << a << ' ' << b << '\n';
                cd[i][j].push_back(min(a, b));
            }
            else {
                int j = x;
                int a = pop(i, j), b = pop(i, j), c = pop(i, j);
                cout << "3 " << a << ' ' << b << ' ' << c << '\n';
                cd[i][j + 1].push_back(min({a, b, c}));
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> T;
    while (T--) work();
}