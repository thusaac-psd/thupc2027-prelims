#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
int T, la, lb;
string a, b;
int cnta[1000], cntb[1000];
void solve(){
	for (int i = 'a'; i <= 'z'; ++i){
		cnta[i] = 0;
		cntb[i] = 0;
	}
	cin >> a >> b;
	la = a.length();
	lb = b.length();
	a = "#" + a;
	b = "#" + b;
	for (int i = 1; i <= la; ++i){
		++cnta[a[i]];
	}
	for (int i = 1; i <= lb; ++i){
		++cntb[b[i]];
	}
	for (int i = 'a'; i <= 'z'; ++i){
		if ((cnta[i] - cntb[i]) % 2 != 0){
			cout << 0;
			return;
		}
	}
	cout << 1;
	return;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while(T--){
		solve();
	}
	return 0;
}
