#include <iostream>
using namespace std;
#define int long long
int T;
struct vec {
    int x, y;
} ini[3], tar[3], dif[3];
int per[3];
bool decomp(vec A, int x, int y, int u, int v) {
    return (1ll * y * A.x - 1ll * x * A.y) % (1ll * u * y - 1ll * x * v) == 0 && (1ll * u * A.y - 1ll * v * A.x) % (1ll * u * y - 1ll * x * v) == 0;
}
signed main() {
    cin >> T;
    while(T--) {
        int a, b, c, d, e, f;
        cin >> a >> b >> c >> d >> e >> f;
        ini[0].x = c - a; ini[0].y = d - b;
        ini[1].x = e - c; ini[1].y = f - d;
        ini[2].x = a - e; ini[2].y = b - f;
        dif[0].x = a; dif[0].y = b;
        dif[1].x = c; dif[1].y = d;
        dif[2].x = e; dif[2].y = f;
        cin >> a >> b >> c >> d >> e >> f;
        tar[0].x = c - a; tar[0].y = d - b;
        tar[1].x = e - c; tar[1].y = f - d;
        tar[2].x = a - e; tar[2].y = b - f;
        dif[0].x -= a; dif[0].y -= b;
        dif[1].x -= c; dif[1].y -= d;
        dif[2].x -= e; dif[2].y -= f;
        for(int i = 0; i <= 2; ++i) {
            per[i] = -1;
            for(int j = 0; j <= 2; ++j) {
                if(tar[j].x == ini[i].x && tar[j].y == ini[i].y) {
                    per[i] = j;
                }
            }
        }
        if(per[0] == -1 || per[1] == -1 || per[2] == -1) {
            cout << "No\n";
            continue;
        }
        if(per[0] + per[1] + per[2] != 3) {
            cout << "No\n";
            continue;
        }
        if(per[0] * per[1] + per[0] * per[2] + per[1] * per[2] != 2) {
            cout << "No\n";
            continue;
        }
        if(per[0] * per[1] * per[2] != 0) {
            cout << "No\n";
            continue;
        }
        if(decomp(dif[0], ini[0].x - ini[1].x, ini[0].y - ini[1].y, ini[1].x - ini[2].x, ini[1].y - ini[2].y) && decomp(dif[1], ini[0].x - ini[1].x, ini[0].y - ini[1].y, ini[1].x - ini[2].x, ini[1].y - ini[2].y) && decomp(dif[2], ini[0].x - ini[1].x, ini[0].y - ini[1].y, ini[1].x - ini[2].x, ini[1].y - ini[2].y)) {
            cout << "Yes\n";
        }
        else {
            cout << "No\n";
        }
    }
    return 0;
}
