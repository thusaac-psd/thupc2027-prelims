#include <bits/stdc++.h>
using namespace std;
int n;
signed main(){
	cin >> n;
	int m = (n + 1 >> 1);
	if (n % 2 == 0){
		cout << m << '\n';
		cout << 1 << ' ' << m << '\n';
		for (int i = m;i >= 2;i--){
			cout << i << ' ' << n + 1 - i << '\n';
		}
		cout.flush();
		string s;
		cin >> s;
		int x = 0;
		for (int i = 1;i < m;i++){
			if (s[i] == '0') x = i;
		}
		if (s[0] == '1') cout << m - x << '\n';
		else cout << m + x + 1 << '\n';
		cout.flush();
	} 
	else{
		cout << m << '\n';
		cout << 1 << ' ' << m << '\n';
		for (int i = m;i >= 2;i--){
			cout << i << ' ' << n + 1 - i << '\n';
		}
		cout.flush();
		string s;
		cin >> s;
		int x = 0;
		for (int i = 1;i < m;i++){
			if (s[i] == '0') x = i;
		}
		if (s[0] == '1') cout << m - x << '\n';
		else cout << m + x << '\n';
		cout.flush();
	}
	return 0;
}
