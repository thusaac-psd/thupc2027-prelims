#include <bits/stdc++.h>
using namespace std;
#define int __int128
#define fi first
#define se second
#define pii pair<int, int>
#define ppc __builtin_popcountll
#define ctz __builtin_ctzll
#define ld double

int read() {
	int x = 0, k = 1; char c = getchar();
	while (c != '-' && (c < '0' || c > '9')) c = getchar();
	if (c == '-') k = -1, c = getchar();
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48), c = getchar();
	return x * k;
}

const int N = 2e5 + 7;
const int M = 1007;

int n;
int a[N], b[M][M], c[M][M], tb[M][M], tc[M][M], pw2[N], pw3[N];
set<int> st[M][M];
pair<int, int> GGG(int val) {
	int i = 0, j = 0;
	while (val % 2 == 0) {
		i ++;
		val /= 2;
	}
	while (val % 3 == 0) {
		j ++;
		val /= 3;
	}
	if (val != 1) return {-1, -1};
	return {i, j};
}
int ni, nj;
void solve() {
	pw2[0] = 1; for(int i = 1; i <= 60; i++) pw2[i] = pw2[i - 1] * 2;
	pw3[0] = 1; for(int i = 1; i <= 40; i++) pw3[i] = pw3[i - 1] * 3;
	n = read(); int g = 0; int sum = 0;
	for (int i = 1; i <= n; i ++) {
		a[i] = read(); sum += a[i];
		g = __gcd(g, a[i]);
	}
	for (int i = 1; i <= n; i ++) {
		a[i] /= g;
		pair<int, int> res = GGG(a[i]);
		if (res.first == -1) {
			cout << "No\n";
			return ;
		}
	}
	sum/=g;
	for (int i = 1; i <= n; i ++) {
		pair<int, int> res = GGG(a[i]);
		b[res.first][res.second] ++;
		st[res.first][res.second].insert(i);
	}
	bool OKOKOK = true;
	 {
//		cout << sum << '\n';
		pair<int, int> res = GGG(sum);
		if(res.first == -1) {puts("No"); return;}
		ni = res.first, nj = res.second;
	} 
	vector<pair<pii, int> > op;
//		for (int I = 0; I <= ni; I++, puts("")) 
//		for (int J = 0; J <= nj; J++) cout << b[I][J] << ' '; puts("");
	c[ni][nj] = 1;
	for (int i = ni; i >= 0; i--) {
//		for (int I = 0; I <= ni; I++, puts("")) 
//		for (int J = 0; J <= nj; J++) cout << c[I][J] << ' '; puts("");
		int sss = 0;
		for (int j = 0; j <= nj; j ++) {
			tb[i][j] = b[i][j], tc[i][j] = c[i][j];
			sss += b[i][j] * pw3[j];
			sss -= c[i][j] * pw3[j];
		}
		for(int j = nj; j >= 0; j--) {
			int sss = 0, sst = 0;
			for(int ij = j - 1; ij >= 0; ij--)
				sss += b[i][ij] * pw3[ij], 
				sss -= c[i][ij] * pw3[ij], 
				sst = max(sst, sss);
			swap(sss, sst);
			c[i][j] -= b[i][j];
			int ttt = max((int)0, ((sss + pw3[j] - 1) / pw3[j]));
//			cout << "	"<<j << ' ' << sss << ' ' << ttt <<' '<<c[i][j] << ' ' << b[i][j]<< '\n';
			
//		for (int I = 0; I <= ni; I++, puts("")) 
//		for (int J = 0; J <= nj; J++) cout << c[I][J] << ' '; puts("");
			if(j != 0) {
				c[i][j] -= ttt;
				c[i][j - 1] += ttt * 3;
				for(int joifwadj = 1; joifwadj <= ttt; joifwadj++)
					op.push_back({{i, j - 1}, 0});
			}
			if(c[i][j] < 0) {puts("No"); return;}
		}
//		for (int I = 0; I <= ni; I++, puts("")) 
//		for (int J = 0; J <= nj; J++) cout << c[I][J] << ' '; puts("");
		if(i != 0) {
			for(int j = nj; j >= 0; j--) {
				for(int joifwadj = 1; joifwadj <= c[i][j]; joifwadj++) op.push_back({{i - 1, j}, 1});
				c[i - 1][j] = c[i][j] * 2;
				c[i][j] = 0;
			}
		}
	}
	reverse(op.begin(), op.end());
	puts("Yes");
	cout << op.size() << '\n';
	for(pair<pii, int> i : op) {
//		for (int I = 0; I <= ni; I++, puts("")) 
//		for (int J = 0; J <= nj; J++, cout << '	') for(int ii:st[I][J]) cout << ii; puts("");
		int xxx = i.fi.fi, xxy = i.fi.se;
		if(i.se == 0) {
			cout << "3 ";
			int ttmmp;
			for(int iii = 0; iii < 3; iii++) {
				if(iii == 0) ttmmp = *st[xxx][xxy].begin();
				cout << (long long)*st[xxx][xxy].begin()<<' ', st[xxx][xxy].erase(st[xxx][xxy].begin());
			}
			st[xxx][xxy + 1].insert(ttmmp);
		} else {
			cout << "2 ";
			int ttmmp;
			for(int iii = 0; iii < 2; iii++) {
				if(iii == 0) ttmmp = *st[xxx][xxy].begin();
				cout << (long long)*st[xxx][xxy].begin()<<' ', st[xxx][xxy].erase(st[xxx][xxy].begin());
			}
			st[xxx + 1][xxy].insert(ttmmp);
		}
		puts("");
	}
}
void clr() {
	for (int i = ni + 5; i >= 0; i--) 
		for (int j = 0; j <= nj + 5; j ++) 
			tb[i][j] = tc[i][j] = b[i][j] = c[i][j] = 0, st[i][j].clear();
	
}
signed main() {
//	freopen("data.in", "r", stdin);
//	freopen("data.out", "w", stdout);
	int qwq = read();
	while (qwq --)
		solve(), clr();
	return 0;
}