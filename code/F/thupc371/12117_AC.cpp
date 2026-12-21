#include <bits/stdc++.h>
#define LL long long
#define int long long
using namespace std;
const int NR = 2e5 + 5, XR = 38, YR = 60;
//XR log_3(1e18), YR log_2(1e18)

int n, b[XR + 5][YR + 5], c[YR + 5];
LL a[NR], S;
vector<int> vec[XR + 5][YR + 5];

struct Ans {
    int a, b, c, d;
};
vector<Ans> ans;

void upd2(int i, int j) {
    int x = vec[i][j].back(); vec[i][j].pop_back();
    int y = vec[i][j].back(); vec[i][j].pop_back();
    b[i][j] -= 2;
    ++b[i][j - 1];
    vec[i][j - 1].push_back(min(x, y));
    ans.push_back({2, x, y, 0});
}

void upd3(int i, int j) {
    int x = vec[i][j].back(); vec[i][j].pop_back();
    int y = vec[i][j].back(); vec[i][j].pop_back();
    int z = vec[i][j].back(); vec[i][j].pop_back();
    b[i][j] -= 3;
    ++b[i - 1][j];
    vec[i - 1][j].push_back(min(min(x, y), z));
    ans.push_back({3, x, y, z});
}

void work() {
    memset(b, 0, sizeof(b));
    for (int i = 0; i <= XR; i++)
        for (int j = 0; j <= YR; j++) vec[i][j].clear();
    ans.clear();
    cin >> n, S = 0;
    for (int i = 1; i <= n; i++) cin >> a[i], S += a[i];
    for (int i = 1; i <= n; i++) {
        if (S % a[i]) return cout << "No\n", void();
        int x = 0, y = 0;
        a[i] = S / a[i];
        while (a[i] % 2 == 0) a[i] /= 2, ++x;
        while (a[i] % 3 == 0) a[i] /= 3, ++y;
        if (a[i] != 1) return cout << "No\n", void();
        ++b[y][x], vec[y][x].push_back(i);
    }
    for (int i = XR; i > 0; i--) {
        memset(c, 0, sizeof(c));
        for (int j = 0; j <= YR; j++) {
            c[j + 1] = c[j] + c[j] - b[i][j];
            if (c[j + 1] < 0) c[j + 1] = (c[j + 1] % 3 + 3) % 3;
            if (c[j + 1] * 2 > n) return cout << "No\n", void();
        }
        if (c[YR + 1] > 0) return cout << "No\n", void();
        for (int j = YR; j >= 0; j--) {
            if (c[j] * 2 > b[i][j]) return cout << "No\n", void();
            while (c[j]--) upd2(i, j);
            while (b[i][j]) upd3(i, j);
        }
    }
    for (int j = YR; j > 0; j--) {
        if (b[0][j] & 1) return cout << "No\n", void();
        while (b[0][j]) upd2(0, j);
    }
    cout << "Yes\n";
    cout << ans.size() << '\n';
    for (auto [a, b, c, d] : ans) {
        if (a == 2) cout << 2 << ' ' << b << ' ' << c << '\n';
        else cout << 3 << ' ' << b << ' ' << c << ' ' << d << '\n';
    }
}

signed main() {
    // freopen("F1.in", "r", stdin);
    ios::sync_with_stdio(0), cin.tie(0);
    int T; cin >> T;
    while (T--) work();
    cerr << (double)clock() / CLOCKS_PER_SEC << endl;
    return 0;
}