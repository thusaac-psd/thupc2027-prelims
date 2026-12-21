#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
ll T;
ll tmp[30];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while (T--) {
		string a, b;
		cin >> a >> b;
		memset(tmp, 0, sizeof(tmp));
		for (int i = 0; i < a.size(); i++) {
			tmp[a[i] - 'a']++;
		}
		for (int i = 0; i < b.size(); i++) {
			tmp[b[i] - 'a']++;
		}
		bool ok = true;
		for (int i = 0; i <= 27; i++) {
			if (tmp[i] & 1) {
				ok = false;
				break;
			}
		}
		cout << ok;
	}
	return 0;
}