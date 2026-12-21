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
vector<pii> ask;
string s;

pii solve(int l ,int r) {
	int mid = l + r >> 1;
	if (l == r) return {l ,l};
	if (l + 1 == r) return {l ,r};
	int L = solve(l ,mid).sd ,R = solve(mid + 1 ,r).ft;
	ask.push_back({L ,R});
	return {mid ,mid + 1};
}

void work() {
	n = read() ,ask.clear();
	int M = solve(1 ,n).ft;
	ask.push_back({1 ,M});
	cout << ask.size() << endl;
	reverse(ask.begin() ,ask.end());
	for (auto [l ,r] : ask) {
		cout << l << " " << r << endl;
	}
	cin >> s;
	int cur = 0;
	int l = 1 ,r = n;
	for (auto [L ,R] : ask) {
		int mid = l + r >> 1;
		if (R == mid) {
			if (s[cur] == '1') r = mid;
			else l = mid + 1;
		} else {
			if (s[cur] == '1') l = mid + 1;
			else r = mid;
		}
		cur++;
	}
	cout << l << endl;
}

int main() {
	int T = read();
	while (T--) work(); 
    return 0;
}
/*
1
8

*/