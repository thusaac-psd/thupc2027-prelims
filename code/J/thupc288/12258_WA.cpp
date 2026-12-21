#include <bits/stdc++.h>
using namespace std;
int T, n;
string s;
int c[300005];
int op[300005], cnt; 
int main() {
	ios :: sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> T;
	while(T--) {
		cin >> n;
		cin >> s;
		for(int i = 0; i <= n - 1; ++i) {
			c[i + 1] = s[i] - '0';
		}
		int fl1 = 0, fl2 = 0, fl3 = 0; 
		int L = 0, R = 0; 
		cnt = 0;
		for(int i = 1; i <= n - 2; ++i) {
			if(c[i] == c[i + 1] && c[i + 1] == c[i + 2] && c[i] == 0) {
				fl1 = 1;
				L = i, R = i + 2;
				break;
			}
			if(c[i] == c[i + 1] && c[i + 1] == c[i + 2] && c[i] == 1) {
				fl2 = 1;
				op[++cnt] = i + 1;
				L = i, R = i + 2;
				c[i] = c[i + 1] = c[i + 2] = 0;
				break;
			}
		} 
		if(c[1] == c[2] || c[n - 1] == c[n]) {
			fl3 = 1;
		}
		if(!fl1 && !fl2 && !fl3) {
			cout << -1 << '\n';
			continue; 
		}
		if(L == 0) {
			if(c[1] == c[2]) {
				if(c[1] == 0) {
					L = 1, R = 2;
				}
				else {
					op[++cnt] = 1;
					c[1] = c[2] = 0;
					L = 1, R = 2;
				}
			}
			else {
				if(c[n] == 0) {
					L = n - 1, R = n;
				}
				else {
					op[++cnt] = 1;
					c[n - 1] = c[n] = 0;
					L = n - 1, R = n;
				}
			}
		}
		while(L != 1 || R != n) {
			while(L >= 2 && c[L - 1] == 0) {
				--L;
			}
			while(R <= n - 1 && c[R + 1] == 0) {
				++R;
			}
			if(L == 1 && R == n) {
				break;
			}
			if(L >= 2 && R <= n - 1) {
				if(R <= n - 3 && c[R + 1] == 1 && c[R + 2] == 1 && c[R + 3] == 1) {
					op[++cnt] = R + 2;
					c[R + 1] = c[R + 2] = c[R + 3] = 0;
					R += 3;
				} 
				else if(L >= 4 && c[L - 1] == 1 && c[L - 2] == 1 && c[L - 3] == 1) {
					op[++cnt] = L - 2;
					c[L - 1] = c[L - 2] = c[L - 3] = 0;
					L -= 3;
				}
				else {
					int Rc = 1;
					if(R <= n - 2 && c[R + 2] == 1) {
						++Rc;
					} 
					int Lc = 1;
					if(L >= 3 && c[L - 2] == 1) {
						++Lc; 
					}
					if(Rc + Lc >= 3) {
						if(Rc == 1) {
							op[++cnt] = R - 1;
							c[R] = c[R - 1] = c[L] = 1;
							op[++cnt] = R;
							c[R] = c[R - 1] = c[R + 1] = 0;
							op[++cnt] = L - 1;
							c[L - 2] = c[L - 1] = c[L] = 0;
							L = L - 2;
							R = R + 1;
						} 
						else {
							op[++cnt] = L + 1;
							c[R] = c[L + 1] = c[L] = 1;
							op[++cnt] = R + 1;
							c[R] = c[R + 1] = c[R + 2] = 0;
							op[++cnt] = L;
							c[L + 1] = c[L] = c[L - 1] = 0;
							L = L - 1;
							R = R + 2;
						}
					}
					else {
						if(R <= n - 2) {
							op[++cnt] = R - 1;
							c[R] = c[R - 1] = c[L] = 1;
							op[++cnt] = R;
							c[R] = c[R - 1] = c[R + 1] = 0;
							L = L + 1;
							R = R + 2;
						} 
						else if(L >= 3) {
							op[++cnt] = L + 1;
							c[L] = c[L + 1] = c[R] = 1;
							op[++cnt] = L;
							c[L - 1] = c[L] = c[L + 1] = 0;
							L = L - 2;
							R = R - 1;
						}
						else {
							op[++cnt] = R - 1;
							c[R] = c[R - 1] = c[L] = 1;
							op[++cnt] = R;
							c[R] = c[R - 1] = c[R + 1] = 0;
							op[++cnt] = 1;
							c[1] = c[2] = 0;
							L = 1;
							R = n; 
						}
					}
				}
			} 
			else {
				if(L == 1) {
					if(R <= n - 3 && c[R + 1] == 1 && c[R + 2] == 1 && c[R + 3] == 1) {
						op[++cnt] = R + 2;
						c[R + 1] = c[R + 2] = c[R + 3] = 0;
						R += 3;
					}
					else if(c[R + 2] == 0 || R == n - 1) {
						op[++cnt] = 1;
						c[1] = c[2] = 1;
						op[++cnt] = 2;
						c[1] = c[2] = c[R + 1] = 0;
						R += 1;
					}
					else {
						if(R >= 3) {
							op[++cnt] = 2;
							c[1] = c[2] = c[R] = 1;
							op[++cnt] = R + 1;
							c[R] = c[R + 1] = c[R + 2] = 0;
							op[++cnt] = 1;
							c[1] = c[2] = 0;
							R += 2; 
						} 
						else {
							op[++cnt] = 1;
							c[1] = c[2] = 1;
							op[++cnt] = 3;
							c[3] = c[4] = 0;
							op[++cnt] = 1;
							c[1] = c[2] = 0; 
							R += 2; 
						}
					}
				} 
				else {
					if(L >= 4 && c[L - 1] == 1 && c[L - 2] == 1 && c[L - 3] == 1) {
						op[++cnt] = L - 2;
						c[L - 1] = c[L - 2] = c[L - 3] = 0;
						L -= 3; 
					}
					else if(c[L - 2] == 0 || L == 2) {
						op[++cnt] = n;
						op[++cnt] = n - 1;
						c[L - 1] = 0;
						L -= 1;
					}
					else {
						if(L <= n - 2) {
							op[++cnt] = n - 1;
							op[++cnt] = L - 1;
							op[++cnt] = n;
							c[L - 1] = c[L - 2] = 0;
							L -= 2;
						}
						else {
							op[++cnt] = n;
							op[++cnt] = n - 2;
							op[++cnt] = n;
							c[n - 2] = c[n - 3] = 0;
							L -= 2;
						}
					}
				}
			}
		}
		cout << cnt << '\n';
		for(int i = cnt; i >= 1; --i) {
			cout << op[i] << ' ';
		}
		cout << '\n';
	}
} 