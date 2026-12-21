#include <bits/stdc++.h>
using namespace std;
int T,flg,cnt[30],cnt2[30];
string A,B;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> T;
	while(T--){
		flg = 0;
		cin >> A >> B;
		for(int i = 0;i < A.length();i++) cnt[A[i] - 'a']++;
		for(int i = 0;i < B.length();i++) cnt2[B[i] - 'a']++;
		for(int i = 0;i < 26;i++){
			if((cnt[i] & 1) ^ (cnt2[i] & 1)) flg = 1;
			cnt[i] = cnt2[i] = 0;
		}
		cout << !flg;
	}
	return 0;
}