#include <iostream>
#include <cstring>
using namespace std;
int n;
int main() {
	ios::sync_with_stdio(false);
	cin >> n;
	string Ans;
	if (n == 2) {
		cout << 1 << endl << "1 1" << endl;
		cin >> Ans;
		if (Ans[0] == '1') cout << "1" << endl;
		else cout << "2" << endl;
		return 0;
	}
	if (n == 3) {
		cout << 2 << endl;
		cout << "1 2" << endl;
		cout << "2 3" << endl;
		cin >> Ans;
		if (Ans[0] == '1' && Ans[1] == '0') cout << 1;
		if (Ans[0] == '1' && Ans[1] == '1') cout << 2;
		if (Ans[0] == '0' && Ans[1] == '1') cout << 3;
		cout << endl;
		return 0;
	}
	cout << (n + 1) / 2 << endl;
	int lr = 2;
	for (int i = 1; i <= (n + 1) / 2; i++) {
		if (i == 1) cout << "1 2" << endl;
		else {
			cout << lr << ' ';
			lr = min(n - 1, lr + 2);
			cout << lr << endl;
		}
	}
	cin >> Ans;
	Ans = ' ' + Ans;
	int l = 1, r = 2;
	bool Ok = 0;
	for (int i = 1; i <= (n + 1) / 2; i++) {
		if (i == 1 && Ans[i] == '1' && Ans[i + 1] == '0') {
			cout << 1 << endl;
			Ok = 1;
			break ;
		}
		if (i == (n + 1) / 2 && Ans[i] == '1' && Ans[i - 1] == '0') {
			cout << n - 1 << endl;
			Ok = 1;
			break ;
		}
		if (Ans[i] == '1' && Ans[i - 1] == '0' && Ans[i + 1] == '0') {
			cout << l + 1 << endl;
			Ok = 1;
			break ;
		}
		if (Ans[i] == '1' && Ans[i - 1] == '1') {
			cout << l << endl;
			Ok = 1;
			break ;
		}
		l = r;
		r = min(l + 2, n - 1);
	}
	if (!Ok) {
		cout << n << endl;
	}
	return 0;
}