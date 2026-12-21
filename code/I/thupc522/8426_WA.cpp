#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
const int N = 130;
using db = long double;
using ll = long long; 
typedef __int128 i128;
const db eps = 1e-8;
db a[N][N];
int res[N][N]; 
#define int ll
inline bool Gauss(int n) {
	for (int i = 1; i <= n; i++) {
		int res = i;
		for (int j = i + 1; j <= n; j++) if (fabs(a[res][i]) < fabs(a[j][i])) res = j;
		swap(a[res], a[i]);
		if (fabs(a[i][i]) < eps) return false;
		for (int j = n + 1; j >= i; j--) a[i][j] /= a[i][i];
		for (int j = 1; j <= n; j++) {
			if (i == j) continue;
			for (int k = n + 1; k >= i; k--) {
				a[j][k] -= a[j][i] * a[i][k];
			}
		}
	}
	return true;
}
inline bool ii(db x) {
	return fabs(x - int(x)) < eps;
}
signed main() {
	int n;
	cin >> n;
	while (n--) {
		int x1, y1, x2, y2, x3, y3, x4, y4, x5, y5, x6, y6;
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4 >> x5 >> y5 >> x6 >> y6;
		bool flag = 1;
		i128 S = (i128)(x2-x1) * (y3-y1) - (i128)(y2-y1) * (x3-x1);
        auto calc = [&](int i,int x,int y)
        {
            i128 s2=(i128)(x-x1)*(y3-y1)-(i128)(y-y1)*(x3-x1);
            i128 s3=(i128)(x2-x1)*(y-y1)-(i128)(y2-y1)*(x-x1);
            if(s2%S||s3%S) flag=0;
            res[i][2]=s2/S,res[i][3]=s3/S,res[i][1]=(i128)1-res[i][2]-res[i][3];
        };
        auto find_eq = [&](int r)
        {
            int eq=0;
            if(res[1][r] == res[2][r] && res[1][r] !=res[3][r]) eq=3;
            if(res[1][r] == res[3][r] && res[1][r] !=res[2][r]) eq=2;
            if(res[2][r] == res[3][r] && res[1][r] !=res[2][r]) eq=1;
            return eq;
        };calc(1,x4,y4),calc(2,x5,y5),calc(3,x6,y6);
		int eq1 = find_eq(1), eq2 = find_eq(2), eq3 = find_eq(3);
//		for (int i = 1; i <= 3; i++) {
//			for (int j = 1; j <= 3; j++) cout << res[i][j] << " ";
//			cout << endl;
//		}
//		cout << eq1 << " " << eq2 << " " << eq3 << endl;
		if (!eq1 || !eq2 || !eq3) flag = 0; 
		if (eq1 == eq2 || eq2 == eq3 || eq3 == eq1) flag = 0;
		i128 cs = (i128)res[eq1][1] + res[eq2][2] + res[eq3][3], f = -1;
		if (cs == 3) f = 1;
		if (cs != 3 && cs != -1) flag = 0;
		int ct1 = res[eq1 == 1 ? 2 : 1][1];
		int ct2 = res[eq2 == 1 ? 2 : 1][2];
		int ct3 = res[eq3 == 1 ? 2 : 1][3];
		if (ct1 + f != res[eq1][1] || ct2 + f != res[eq2][2] || ct3 + f != res[eq3][3]) flag = 0;
		int m1 = (res[eq1][1] % 3 + 3) % 3;
		int m2 = (res[eq2][2] % 3 + 3) % 3;
		int m3 = (res[eq3][3] % 3 + 3) % 3;
		if (eq1 == 1 && eq2 == 2 && eq3 == 3) flag &= (m1 == m2 && m2 == m3);
		if (eq1 == 2 && eq2 == 3 && eq3 == 1) 
            flag &= ((m1 == 2 && m2 == 1 && m3 == 0) || m1 == 0 && m2 == 2 && m3 == 1 || m1 == 1 && m2 == 0 && m3 == 2);
		if (eq1 == 3 && eq2 == 1 && eq3 == 2) 
            flag &= ((m1 == 2 && m2 == 0 && m3 == 1) || m1 == 0 && m2 == 1 && m3 == 2 || m1 == 1 && m2 == 2 && m3 == 0);
		if (eq1 == 1 && eq2 == 3 && eq3 == 2) flag &= (m1 == 0 && m2 == 1 && m3 == 1 || m1 == 1 && m2 == 2 && m3 == 2 || m1 == 2 && m2 == 0 && m3 == 0);
		if (eq1 == 2 && eq2 == 1 && eq3 == 3) flag &= (m1 == 0 && m2 == 0 && m3 == 2 || m1 == 1 && m2 == 1 && m3 == 0 || m1 == 2 && m2 == 2 && m3 == 1);
		if (eq1 == 3 && eq2 == 2 && eq3 == 1) flag &= (m1 == 0 && m2 == 2 && m3 == 0 || m1 == 1 && m2 == 0 && m3 == 1 || m1 == 2 && m2 == 1 && m3 == 2);
		if (flag) cout << "Yes\n";
		else cout << "No\n";
	}
}
