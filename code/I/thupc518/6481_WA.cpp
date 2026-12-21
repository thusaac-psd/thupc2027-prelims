#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;
#define int long long 
int f(int x1, int x2, int y1, int y2) {
	return x1 * y2 - x2 * y1;
}
int g[6][4] = {{1, 0, 0, 1},
               {0, -1, -1, 0},
               {-1, 0, 1, 1},
        	   {1, 1, 0, -1},
               {0, 1, -1, -1},
               {-1, -1, 1, 0}};

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
    int T;
    cin >> T;
    while(T--) {
    	int x1, y1, x2, y2, x3, y3;
    	int u1, v1, u2, v2, u3, v3;
    	cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    	cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
    	int x21 = x2 - x1, y21 = y2 - y1;
    	int x31 = x3 - x1, y31 = y3 - y1;
    	int S1 = abs(f(x21, y21, x31, y31));
		int u21 = u2 - u1, v21 = v2 - v1;
    	int u31 = u3 - u1, v31 = v3 - v1;
    	int S2 = abs(f(u21, v21, u31, v31));
    	if(S1 != S2) {
    		cout << "No\n";
    		continue;
		}
		int dx = u1 - x1, dy = v1 - y1;
        int f1 = f(dx, dy, x31, y31), f2 = f(x21, y21, dx, dy);
        if(f1 % S1 != 0 || f2 % S1 != 0) {
        	cout << "No\n";
        	continue;
		}
        int a = f1 / S1, b = f2 / S1;
        int c = ((a - b) % 3 + 3) % 3;
        if(c != 0) {
			cout << "No\n";
			continue;
		}
		bool flag = 0;
		for(int i = 0; i < 6 && !flag; ++i) {
			int nx1 = g[i][0] * x21 + g[i][1] * x31;
			int ny1 = g[i][0] * y21 + g[i][1] * y31;
			int nx2 = g[i][2] * x21 + g[i][3] * x31;
			int ny2 = g[i][2] * y21 + g[i][3] * y31;
			if(nx1 == u21 && ny1 == v21 && nx2 == u31 && ny2 == v31)
				flag = 1;
		}
		cout << (flag ? "Yes\n" : "No\n");
	}
    return 0;
}