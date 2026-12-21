#include <bits/stdc++.h>
using namespace std;

int T;

int exgcd(int x, int y, int& a, int& b) {
    if (y == 0) {
        a = 1, b = 0;
        return x;
    }
    int g = exgcd(y, x % y, b, a);
    b -= x / y * a;
    return g;
}

void checkgeo(long long x, long long y) {
    int a = (y - x) % 3;
    if (a) cout << "No\n";
    else cout << "Yes\n";
}

void work() {
    int xai, yai, xbi, ybi, xci, yci;
    int xae, yae, xbe, ybe, xce, yce;
    cin >> xai >> yai >> xbi >> ybi >> xci >> yci;
    cin >> xae >> yae >> xbe >> ybe >> xce >> yce;
    if (
        xae - xbe == xai - xbi &&
        xae - xce == xai - xci &&
        yae - ybe == yai - ybi &&
        yae - yce == yai - yci
    ) void(0);
    else if (
        xbe - xce == xai - xbi &&
        xbe - xae == xai - xci &&
        ybe - yce == yai - ybi &&
        ybe - yae == yai - yci
    ) void(0);
    else if (
        xce - xae == xai - xbi &&
        xce - xbe == xai - xci &&
        yce - yae == yai - ybi &&
        yce - ybe == yai - yci
    ) void(0);
    else if (
        xae - xbe == xai - xbi &&
        xce - xbe == xai - xci &&
        yae - ybe == yai - ybi &&
        yce - ybe == yai - yci
    ) void(0);
    else if (
        xbe - xce == xai - xbi &&
        xae - xce == xai - xci &&
        ybe - yce == yai - ybi &&
        yae - yce == yai - yci
    ) void(0);
    else if (
        xce - xae == xai - xbi &&
        xbe - xae == xai - xci &&
        yce - yae == yai - ybi &&
        ybe - yae == yai - yci
    ) void(0);
    else {
        cout << "No\n";
        return;
    }
    int dx = xae - xai, dy = yae - yai;
    int xs1 = xai - xbi, xs2 = xai - xci;
    int ys1 = yai - ybi, ys2 = yai - yci;
    bool xzz = xs1 == 0 && xs2 == 0, yzz = ys1 == 0 && ys2 == 0;
    if (xzz) {
        if (dx) {
            cout << "No\n";
            return;
        }
    }
    if (yzz) {
        if (dy) {
            cout << "No\n";
            return;
        }
    }
    if (xzz && yzz) {
        cout << "Yes\n";
        return;
    }
    if (xzz) {
        int a, b, g = exgcd(ys1, ys2, a, b);
        if (dy % g) cout << "No\n";
        else checkgeo(1ll * a * (dy / g), 1ll * b * (dy / g));
        return;
    }
    if (yzz) {
        int a, b, g = exgcd(xs1, xs2, a, b);
        if (dx % g) cout << "No\n";
        else checkgeo(1ll * a * (dx / g), 1ll * b * (dx / g));
        return;
    }
    long long bp = 1ll * dx * ys1 - 1ll * dy * xs1;
    long long ap = 1ll * dx * ys2 - 1ll * dy * xs2;
    long long q = 1ll * xs2 * ys1 - 1ll * xs1 * ys2;
    if (q == 0) {
        if (bp == 0 && ap == 0) checkgeo(0, 0);
        else cout << "No\n";
        return;
    }
    if (ap % q || bp % q) cout << "No\n";
    else checkgeo(-ap / q, bp / q);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> T;
    while (T--) work();
    return 0;
}