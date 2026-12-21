#include <bits/stdc++.h>
using namespace std;
int T, a[26], b[26];
string A, B;
signed main(){
	cin >> T;
	while (T --> 0){
		cin >> A >> B;
		memset(a, 0, sizeof(a)), memset(b, 0, sizeof(b));
		for (int i = 0; i < A.size(); a[A[i ++] - 'a'] ^= 1 ) ;
		for (int i = 0; i < B.size(); b[B[i ++] - 'a'] ^= 1 ) ;
		bool flag = true;
		for (int i = 0; i < 26; flag &= a[i] == b[i], ++ i ) ;
		cout << flag ;
	}
	return 0;
} 