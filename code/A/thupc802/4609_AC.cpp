#include <bits/stdc++.h>
using namespace std;
const int _ = 2000010;
int top, t, ca[33], cb[33];
string a, b;
int main(){
	ios :: sync_with_stdio(0), cin. tie(0), cout. tie(0);
cin >> t;
while(t --){
	for(int i = 0; i < 26; i ++){
		ca[i] = cb[i] = 0;
	}
	cin >> a >> b;
	if((a. size() + b. size()) & 1){
		cout << 0;
		continue;
	}
	for(auto x : a){
		ca[x - 'a'] ^= 1;
	}
	for(auto x : b){
		cb[x - 'a'] ^= 1;
	}
	bool f = 1;
	for(int i = 0; i < 26; i ++){
		f &= (ca[i] == cb[i]);
	}
	cout << f;
}
	return 0;
}