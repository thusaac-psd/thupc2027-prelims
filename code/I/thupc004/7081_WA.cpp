#include <iostream>
using namespace std;
#define int long long
void solve() {
    int xa, xb, xc;
    int ya, yb, yc;
    int xd, xe, xf;
    int yd, ye, yf;
    cin >> xa >> ya >> xb >> yb >> xc >> yc;
    cin >> xd >> yd >> xe >> ye >> xf >> yf;

    xb -= xa, xc -= xa;
    yb -= ya, yc -= ya;
    xd -= xa, xe -= xa, xf -= xa;
    yd -= ya, ye -= ya, yf -= ya;
    /*
    xb * s + xc * t = xd
    yb * s + yc * t = yd
    -> (xd * yc - yd * xc) / (xb * yc - yb * xc)
    */
    int sd = (xd * yc - yd * xc) / (xb * yc - yb * xc);
    int td = -(xd * yb - yd * xb) / (xb * yc - yb * xc);
    
    int se = (xe * yc - ye * xc) / (xb * yc - yb * xc);
    int te = -(xe * yb - ye * xb) / (xb * yc - yb * xc);
    
    int sf = (xf * yc - yf * xc) / (xb * yc - yb * xc);
    int tf = -(xf * yb - yf * xb) / (xb * yc - yb * xc);

    if (xb * sd + yb * td != xd) {cout << "No\n"; return;}
    if (yb * sd + yc * td != yd) {cout << "No\n"; return;}
    if (xb * se + yb * te != xe) {cout << "No\n"; return;}
    if (yb * se + yc * te != ye) {cout << "No\n"; return;}
    if (xb * sf + yb * tf != xf) {cout << "No\n"; return;}
    if (yb * sf + yc * tf != yf) {cout << "No\n"; return;}

    int l = min(sd, min(se, sf));
    int r = max(sd, max(se, sf));
    int u = min(td, min(te, tf));
    int d = max(td, max(te, tf));
    if (r - l != 1 || d - u != 1 || ((sd + td) & 1)) {
        cout << "No\n"; return;
    }
    
    int A = (xb - xa) * (yc - ya) - (xc - xa) * (yb - ya);
    int B = (xe - xd) * (yf - yd) - (xf - xd) * (ye - yd);

    if (B == 0) {
        cout << "No\n";
        return;
    }

    bool flag = (A < 0) && (B < 0) || (A > 0) && (B > 0);

    if (l == sd && u == td || l == se && u == te || l == sf && u == tf) {
        if (flag) cout << "Yes\n";
        else cout << "No\n";
    }
    else {
        if (flag) cout << "No\n";
        else cout << "Yes\n";
    }
}
signed main() {
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
