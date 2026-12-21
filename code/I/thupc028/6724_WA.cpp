#include <bits/stdc++.h>
using namespace std;
#define FILE(x) freopen(x".in", "r", stdin);freopen(x".out", "w", stdout);
int T;
pair <long long, long long> a, b, c, A, B, C;
pair <__int128, __int128> x, y, tmp;
__int128 v;
pair <long long, long long> mov(pair <long long, long long> x, pair <long long, long long> y, pair <long long, long long> z){
	return {y.first + z.first - x.first, y.second + z.second - x.second};
}
bool check(__int128 x, __int128 y){
	return !(y % x);
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while (T--){
		cin >> a.first >> a.second >> b.first >> b.second >> c.first >> c.second >> A.first >> A.second >> B.first >> B.second >> C.first >> C.second;
		b.first -= a.first;
		b.second -= a.second;
		c.first -= a.first;
		c.second -= a.second;
		B.first -= A.first;
		B.second -= A.second;
		C.first -= A.first;
		C.second -= A.second;
		bool f = false, op = false;
		int cnt = 6;
		while (cnt--){
			// cout << b.first << "," << b.second << " " << c.first << "," << c.second << ":" << B.first << "," << B.second << " " << C.first << "," << C.second << "\n";
			if (b.first == B.first && b.second == B.second && c.first == C.first && c.second == C.second){
				A.first -= a.first;
				A.second -= a.second;
				a.first = 0;
				a.second = 0;
				x = mov(a, b, c);
				tmp = mov(b, a, c);
				y = mov(a, tmp, c);
				if (!(y.second * x.first - y.first * x.second)){
					if (!(y.second * x.first - y.first * x.second)){
						if (!x.first){
							if (!y.first){
								if (A.first){
									break;
								}
							} else {
								if (!check(y.first, A.first)){
									break;
								}
							}
						} else {
							if (!check(__gcd((long long)x.first, (long long)y.first), A.first)){
								break;
							}
						}
						cout << "YEs\n";
						f = true;
					}
					break;
				}
				v = (x.first * A.second - x.second * A.first) / (y.second * x.first - y.first * x.second);
				if (!(x.first)){
					if (v * y.first == A.first && check(x.second, A.second - v * y.second)){
						cout << "Yes\n";
						f = true;
					}
					break;
				}
				if (check(y.second * x.first - y.first * x.second, x.first * A.second - x.second * A.first) && check(x.first, A.first - v * y.first)){
					cout << "YEs\n";
					f = true;
				}
				break;
			}
			if (!op){
				b = mov(b, a, c);
			} else {
				c = mov(c, a, b);
			}
			op ^= 1;
		}
		if (!f){
			cout << "NO\n";
		}
	}
	return 0;
}