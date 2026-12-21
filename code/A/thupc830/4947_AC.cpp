#include<bits/stdc++.h>
using namespace std;
string a, b;
void solve(){
	cin >> a >> b;
	int n = a.size(), m = b.size();
	int ma = 0;
	for(int i = 0; i < n; i++) ma ^= (1 << (a[i] - 'a'));
	for(int i = 0; i < m; i++) ma ^= (1 << (b[i] - 'a'));
	if(ma) cout << "0";
	else cout << "1";
}
int main(){
	int T;
	cin >> T;
	while(T--) solve();
}