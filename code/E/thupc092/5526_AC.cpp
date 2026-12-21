#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pii pair<int, int>
#define ft first
#define sd second
ll read() {
    ll n = 0, f = 1; char c = getchar();
    while (c < '0' || c > '9') f = (c == '-') ? -f : f, c = getchar();
    while (c >= '0' && c <= '9') n = n * 10 + c - '0', c = getchar();
    return n * f;
}
template<class T> inline void chkmn(T &x ,T y) { if (y < x) x = y; }
template<class T> inline void chkmx(T &x ,T y) { if (y > x) x = y; }

const int N = 1e5 + 10;

int n;
string s;

void work() {
	cin >> n;
	vector<pii> ask;
	int l = 2 ,r = min(n ,3); 
	while (1) {
		ask.push_back({l ,r});
		if (l == n || r == n && l == n - 1 && (int)ask.size() > 1) break;
		l = r ,r = min(n ,l + 2);
	}
	cout << (int)ask.size() << endl;
	for (auto [l ,r] : ask) cout << l << " " << r << endl;
	cin >> s;
	for (int i = 0;i < (int)ask.size() - 1;i++) {
		if (s[i] == '1' && s[i + 1] == '1' && (i + 2 == (int)ask.size() || s[i + 2] == '0')) {
			cout << ask[i].sd << endl;
			return ;
		}
	}
	int m = ask.size();
	if (s[m - 1] == '1' && (m == 1 || s[m - 2] == '0')) {
		cout << n << endl;
		return ; 
	}
	for (int i = 0;i < m - 1;i++) {
		if ((i == 0 || s[i - 1] == '0') && s[i] == '1' && s[i + 1] == '0') {
			cout << ask[i].sd - 1 << endl;
			return ;
		}
	}
	cout << 1 << endl;
}

int main() {
	int T = 1;
	while (T--) work(); 
    return 0;
}
/*
1
8

*/