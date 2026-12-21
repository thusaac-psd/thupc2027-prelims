#include <iostream>
#include <cstring>
using namespace std;
int n;
int main() {
	ios::sync_with_stdio(false);
	cin >> n;
	cout << n - 1 << endl;
	for (int i = 1; i < n; i++) {
		cout << i << ' ' << i + 1 << endl;
	}
	string Ans;
	cin >> Ans;
	for (int i = 0; i < n - 1; i++) {
		if (Ans[i] == '1' && i == 0) {
			cout << 1 << endl;
			break ;
		}
		if (Ans[i] == '1' && i != 0 && Ans[i - 1] == '1') {
			cout << i + 1 << endl;
			break ;
		}
		if (Ans[i] == '1' && i == n - 2) {
			cout << n << endl;
			break ;
		}
	}
	return 0;
}