#include <bits/stdc++.h>
#define int __int128
#define rep(i, a, b) for(int i = a; i <= b; i++)
#define rev(i, a, b) for(int i = a; i >= b; i--)
using namespace std;
constexpr int N = 5e5 + 10;
constexpr int Inf = 1e9 + 10;

struct P {
    long long x, y;
    bool operator == (P t) const { return t.x == x && t.y == y; }
    P operator - (P t) const { return {x - t.x, y - t.y}; } 
    P operator + (P t) const { return {x + t.x, y + t.y}; } 
}p[3], q[3], o[3];

int a[3][3] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}};

void solve() {
    rep(i, 0, 2) cin >> p[i].x >> p[i].y;
    rep(i, 0, 2) cin >> q[i].x >> q[i].y;

    o[1] = p[1], o[2] = p[2];
    o[0] = p[1] + p[2] - p[0];

    
    rep(i, 0, 2) {
        int gx = __gcd(abs(p[0].x - p[1].x), abs(p[1].x - p[2].x));
        int gy = __gcd(abs(p[0].y - p[1].y), abs(p[1].y - p[2].y));
        bool ok = true;
        int b[3];
        rep(j, 0, 2) b[j] = a[i][j];
        
        rep(j, 0, 2) {
            if(!(q[j] - p[b[j]] == q[0] - p[b[0]])) ok = false;
        }
        
        if(!ok) continue;


        P t = q[0] - p[b[0]];
        if(t.x % gx != 0 || t.y % gy != 0) continue;

        
        int x1 = p[1].x - p[0].x, x2 = p[2].x - p[1].x, X = t.x;
        int y1 = p[1].y - p[0].y, y2 = p[2].y - p[1].y, Y = t.y;
        // cerr << "T: \n";
        // cerr << x1 << " " << x2 << " " << y1 << " " << y2 << " " << X << " " << Y << "\n";
        
        int A, B;
        if(!x1) {
            if(X % x2 != 0) continue;
            B = X / x2;
            if((Y - B * y2) % y1 != 0) continue;
            A = (Y - B * y2) / y1;
        }
        else if(!x2) {
            if(X % x1 != 0) continue;
            A = X / x1;
            if((Y - A * y1) % y2 != 0) continue;
            B = (Y - A * y1) / y2;
        }
        else if(!y1) {
            if(Y % y2 != 0) continue;
            B = Y / y2;
            if((X - B * x2) % x1 != 0) continue; 
            A = (X - B * x2) / x1;
        }
        else if(!y2) {
            if(Y % y1 != 0) continue;
            A = Y / y1;
            if((X - A * x1) % x2 != 0) continue;
            B = (X - A * x1) / x2;
        }

        else {
            // cerr << "T: \n";
            // cerr << x1 << " " << x2 << " " << y1 << " " << y2 << " " << X << " " << Y << "\n";
        
            int g = __gcd(x1, y1);
            int aa = x1 / g, bb = y1 / g;
            x1 *= bb, x2 *= bb, X *= bb;
            y1 *= aa, y2 *= aa, Y *= aa;
            // cerr << x1 << " " << x2 << " " << y1 << " " << y2 << " " << X << " " << Y << "\n\n";
            if(x1 == y1) {
                if((Y - X) % (y2 - x2) != 0) continue; 
                B = (Y - X) / (y2 - x2);
                if((X - B * x2) % x1 != 0) continue;
                A = (X - B * x2) / x1;
            }else {
                if((Y + X) % (y2 + x2) != 0) continue;
                B = (Y + X) / (y2 + x2);
                if((X - B * x2) % x1 != 0) continue;
                A = (X - B * x2) / x1;
            }

        }

        // cerr << A << " " << B << "\n";


        if(((A % 3) + (B % 3) + 6) % 3 == i) {
            cout << "Yes\n";
            return;
        }
    }

    rep(i, 0, 2) p[i] = o[i];

    rep(i, 0, 2) {
        int gx = __gcd(abs(p[0].x - p[1].x), abs(p[1].x - p[2].x));
        int gy = __gcd(abs(p[0].y - p[1].y), abs(p[1].y - p[2].y));
        bool ok = true;
        int b[3];
        rep(j, 0, 2) b[j] = a[i][j];
        
        rep(j, 0, 2) {
            if(!(q[j] - p[b[j]] == q[0] - p[b[0]])) ok = false;
        }
        
        if(!ok) continue;


        P t = q[0] - p[b[0]];
        if(t.x % gx != 0 || t.y % gy != 0) continue;

        
        int x1 = p[1].x - p[0].x, x2 = p[2].x - p[1].x, X = t.x;
        int y1 = p[1].y - p[0].y, y2 = p[2].y - p[1].y, Y = t.y;
        // cerr << "T: \n";
        // cerr << x1 << " " << x2 << " " << y1 << " " << y2 << " " << X << " " << Y << "\n";
        
        int A, B;
        if(!x1) {
            if(X % x2 != 0) continue;
            B = X / x2;
            if((Y - B * y2) % y1 != 0) continue;
            A = (Y - B * y2) / y1;
        }
        else if(!x2) {
            if(X % x1 != 0) continue;
            A = X / x1;
            if((Y - A * y1) % y2 != 0) continue;
            B = (Y - A * y1) / y2;
        }
        else if(!y1) {
            if(Y % y2 != 0) continue;
            B = Y / y2;
            if((X - B * x2) % x1 != 0) continue; 
            A = (X - B * x2) / x1;
        }
        else if(!y2) {
            if(Y % y1 != 0) continue;
            A = Y / y1;
            if((X - A * x1) % x2 != 0) continue;
            B = (X - A * x1) / x2;
        }

        else {
            // cerr << "T: \n";
            // cerr << x1 << " " << x2 << " " << y1 << " " << y2 << " " << X << " " << Y << "\n";
        
            int g = __gcd(x1, y1);
            int aa = x1 / g, bb = y1 / g;
            x1 *= bb, x2 *= bb, X *= bb;
            y1 *= aa, y2 *= aa, Y *= aa;
            // cerr << x1 << " " << x2 << " " << y1 << " " << y2 << " " << X << " " << Y << "\n\n";
            if(x1 == y1) {
                if((Y - X) % (y2 - x2) != 0) continue; 
                B = (Y - X) / (y2 - x2);
                if((X - B * x2) % x1 != 0) continue;
                A = (X - B * x2) / x1;
            }else {
                if((Y + X) % (y2 + x2) != 0) continue;
                B = (Y + X) / (y2 + x2);
                if((X - B * x2) % x1 != 0) continue;
                A = (X - B * x2) / x1;
            }

        }

        // cerr << A << " " << B << "\n";


        if(((A % 3) + (B % 3) + 6) % 3 == i) {
            cout << "Yes\n";
            return;
        }
    }
 
    cout << "No\n";
}


signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    
    long long T = 1;
    cin >> T;
    while(T--) {
        solve();
    }

    return 0;
}