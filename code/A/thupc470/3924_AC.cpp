#include <bits/stdc++.h>
using namespace std;
int T, la, lb, ca[26], cb[26];
string a, b, ans;
void solve(){
	la = a.size(); lb = b.size();
	if((la&1)!=(lb&1)){
		ans += '0';
		return;
	}
	memset(ca, 0, sizeof(ca));
	memset(cb, 0, sizeof(cb));
	for(int i=0; i<la; ++i) ++ca[a[i]-'a'];
	for(int i=0; i<lb; ++i) ++cb[b[i]-'a'];
	for(int i=0; i<26; ++i){
		if((ca[i]&1)!=(cb[i]&1)){
			ans += '0';
			return;
		}
	}
	ans += '1';
	return;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin >> T;
	ans = "";
	while(T--){
		cin >> a >> b;
		solve();
	}
	cout << ans;
	return 0;
}