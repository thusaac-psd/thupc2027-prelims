#include <bits/stdc++.h>
using ll = long long;
using uint = unsigned int;
using ull = unsigned long long;
using namespace std;
const int N = 3e5 + 10;
int n; char S[N];

int main() {
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	int _; cin >> _; 
	while (_ --) {
		cin >> n >> (S + 1);
		int l = 0, r = 0;
		for (int p = 1, q; p <= n; p = q + 1) {
			q = p; while (q + 1 <= n && S[q + 1] == S[p]) ++ q;
			if (q - p + 1 >= 3 && !l) l = p, r = q;
		}
		if (S[1] == S[2] && !l) l = 1, r = 2;
		if (S[n] == S[n - 1] && !l) l = n - 1, r = n;

		if (!l && !r) { cout << "-1\n"; continue; }
		vector<int> opt;

		if (l == 1) {
			if (S[l] == '1') {
				opt.push_back(l); S[l] = S[r] = '0'; r = l + 1;
			}
			for (int p = r + 1, q; p <= n; p = q + 1) {
				q = p; while (q + 1 <= n && S[q + 1] == S[p]) ++ q;
				if (S[p] == '0') { r = q; continue;}
				opt.push_back(r - 1);
				int cur = r - 1;
				while (q - cur + 1 >= 5) opt.push_back(cur + 1), cur += 3;
				if (q - cur + 1 == 3) opt.push_back(cur + 1);
				else if (q - cur + 1 == 4)
					opt.push_back(cur), opt.push_back(cur + 2);
				else if (q - cur + 1 == 2)
					opt.push_back(cur);
				else assert(0);
				for (int i = p; i <= q; i ++) S[i] = '0';
				r = q;
			}
		} else if (r == n) {
			if (S[r] == '1') {
				opt.push_back(r); S[l] = S[r] = '0'; l = r - 1;
			}
			for (int p = l - 1, q; p >= 1; p = q - 1) {
				q = p; while (q - 1 >= 1 && S[q - 1] == S[p]) -- q;
				if (S[p] == '0') { l = q; continue; }
				opt.push_back(l + 1); int cur = l + 1;
				while (cur - q + 1 >= 5) opt.push_back(cur - 1), cur -= 3;
				if (cur - q + 1 == 3) opt.push_back(cur - 1);
				else if (cur - q + 1 == 4) opt.push_back(cur), opt.push_back(cur - 2);
				else if (cur - q + 1 == 2) opt.push_back(cur);
				else assert(0);
				for (int i = q; i <= p; i ++) S[i] = '0';
				l = q;
			}
		} else {
			if (S[l] == '1') { 
				r = l + 2; S[l] = S[l + 1] = S[l + 2] = '0'; opt.push_back(l + 1); 
			}
			while (l > 1 || r < n) {
				while (l > 1 && S[l - 1] == '0') -- l;
				while (r < n && S[r + 1] == '0') ++ r;
				if (l == 1 && r == n) break;
				if (l > 3 && S[l - 1] == '1' && S[l - 2] == '1' && S[l - 3] == '1') {
					opt.push_back(l - 2); S[l - 1] = S[l - 2] = S[l - 3] = '0'; continue;
				}
				if (r <= n - 3 && S[r + 1] == '1' && S[r + 2] == '1' && S[r + 3] == '1') {
					opt.push_back(r + 1); S[r + 1] = S[r + 2] = S[r + 3] = '0'; continue;
				}
				if (l == 1) {
					int p = r + 1, q = p;
					while (q + 1 <= n && S[q + 1] == S[p]) ++ q;
					if (q == p) {
						opt.push_back(r - 1);
						S[r] = S[r - 1] = '1'; r -= 2; continue;
					} else {
						assert(q == p + 1);
						opt.push_back(p); S[p] = S[p + 1] = '0'; continue;
					}
				} else if (r == n) {
					int p = l - 1, q = p;
					while (q - 1 >= 1 && S[q - 1] == S[p]) -- q;
					if (q == p) {
						opt.push_back(l + 1); S[l] = S[l + 1] = '1'; l += 2; continue;
					} else {
						assert(q == p - 1);
						opt.push_back(p); S[p] = S[p - 1] = '0'; continue;
					}
				} else {
					int p = r + 1, q = p;
					while (q + 1 <= n && S[q + 1] == S[p]) ++ q;
					if (q == p) {
						opt.push_back(p - 2);
						S[l] = '1'; S[r - 1] = S[r] = '1';
						l ++, r -= 2; continue;
					} else {
						assert(q == p + 1);
						S[l] = '1'; S[l + 1] = '1'; S[r] = '1';
						l += 2, r --; continue;
					}
				}
			}
		}

		reverse(opt.begin(), opt.end());
		assert((int)opt.size() < n);
		cout << opt.size() << "\n";
		for (int u : opt) cout << u << " ";
		cout << "\n";
	}
	return 0;
}