#include<bits/stdc++.h>
using namespace std;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin >> T;
	while (T--){
		string A, B;
		cin >> A >> B;
		int tot_A[26], tot_B[26];
		memset(tot_A, 0, sizeof(tot_A));
		memset(tot_B, 0, sizeof(tot_B));
		for (char c : A)
			++tot_A[c - 'a'];
		for (char c : B)
			++tot_B[c - 'a'];
		bool found = false;
		for (int i = 0; i <= 25; ++i){
			tot_A[i] %= 2;
			tot_B[i] %= 2;
			if (tot_A[i] != tot_B[i]){
				found = true;
				break;
			}
		}
		if (!found)
			cout << 1;
		else
			cout << 0;
	}
}