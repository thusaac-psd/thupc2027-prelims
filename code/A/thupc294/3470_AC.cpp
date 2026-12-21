#include <bits/stdc++.h>
using namespace std;

namespace SOL {

using i64 = long long;
void debug(const char *msg, ...) {
#ifdef CLESIP
    va_list arg;
    static char pbString[512];
    va_start(arg,msg);
    vsprintf(pbString,msg,arg);
    cerr << "[DEBUG] " << pbString << "\n";
    va_end(arg);
#endif    
}
template<typename T, typename L>
bool chkmax(T &x, L y) { if (x < y) return x = y, true; return false; }
template<typename T, typename L>
bool chkmin(T &x, L y) { if (y < x) return x = y, true; return false; }

void solve() {
	string A, B; cin >> A >> B;

	auto getstr = [&](string str, int offset) {
		string res;

		int cnt = 0; char ch = '#';

		for (int i = offset; i < (int) str.length(); i += 2) {
			if (str[i] != ch) {
				if (cnt & 1)
					res += ch;
				cnt = 1;
				ch = str[i];
			} else {
				cnt += 1;
			}
		}

		if (cnt & 1)
			res += ch;
		return res;
	};

	map<char, int> mpA, mpB;

	for (auto ch : A) {
		mpA[ch] ++;
	}

	for (auto ch : B) {
		mpB[ch] ++;
	}

	for (int i = 0; i < 26; i ++) {
		if (mpA[i + 'a'] % 2 != mpB[i + 'a'] % 2) {
			cout << 0;
			return;
		}
	}


	cout << 1;

	// cerr << getstr(A, 0) << " " << getstr(B, 0) << "\n";
	// cerr << getstr(A, 1) << " " << getstr(B, 1) << "\n";

	// string A0 = getstr(A, 0), B0 = getstr(B, 0);
	// string A1 = getstr(A, 1), B1 = getstr(B, 1);

	// if ((A0 == )) {
	// 	cout << "1\n";
	// } else {
	// 	cout << "0\n";
	// }
}

}
int main() {
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int tt; cin >> tt;
	while (tt --)
		SOL::solve();
	return 0;
}