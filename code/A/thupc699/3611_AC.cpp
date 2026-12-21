#include <bits/stdc++.h>
using namespace std;
const int M = 30;
long long T, n, m, cntA[M], cntB[M];
string A, B;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while (T --){
		cin >> A >> B;
		n = A.size(), m = B.size(), A = " " + A, B = " " + B;
		if (abs(n - m) % 2 == 1){
			cout << '0';
			continue;
		}
		for (int i = 1; i <= 26; i ++)
			cntA[i] = cntB[i] = 0;
		for (int i = 1; i <= n; i ++)
			cntA[A[i] - 96] ++;
		for (int i = 1; i <= m; i ++)
			cntB[B[i] - 96] ++;
		bool flag = 1;
		for (int i = 1; i <= 26; i ++)
			if (cntA[i] % 2 != cntB[i] % 2){
				flag = 0;
				break;
			}
		if (flag)
			cout << '1';
		else cout << '0';
	}
	return 0;
}