#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
ll hs[500];
ll ht[500];
void work() {
	memset(hs, 0,  sizeof hs);
	memset(ht, 0, sizeof ht);
	string s, t;
	cin >> s >> t;
	for(char it:s)
		hs[it]++;
	for(char it:t)
		ht[it]++;
	for(int i = 1; i <= 400; i++) {
		if(hs[i] % 2 != ht[i] % 2) {
			cout << "0";
			return ;
		}
	}
	cout << "1";
	return ;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);     cout.tie(0);
	ll t;
	cin >> t;
	while(t--) 
		work();
	return 0;
}