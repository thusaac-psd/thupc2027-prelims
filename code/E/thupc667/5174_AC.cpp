#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int n, m, l[N], r[N]; 
string s;
int main(){
	cin >> n;
	m = (n + 1) / 2;
	cout << m << endl;
	for (int i = 1;i <= m;i++){
		l[i] = i;
		r[i] = min(i + m - 1, n);
		cout << l[i] << ' ' << r[i] << endl;
	}
	cin >> s;
	s = ' ' + s;
	int fst = 0, lst = 0;
	for (int i = 1;i <= m;i++){
		if (s[i] == '1'){
			if (!fst) fst = i;
			lst = i;
		}
	}
	if (fst == 0)
		cout << n << endl;
	else if (fst == 1)
		cout << lst << endl;
	else cout << (fst + m - 1) << endl; 
}