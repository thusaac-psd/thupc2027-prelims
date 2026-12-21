#include<bits/stdc++.h>
using namespace std;
int n,m;
string s;
int main(){
	cin >> n;
	m = (n + 1) / 2;
	cout << m << '\n';
	for(int i = 1;i <= m;i++){
		cout << i << " " << i + (n / 2) - 1 << '\n';
	}
	cout << endl;
	cin >> s;
	s = ' ' + s;
	if(s[1] == '0' && s[m] == '0'){
		cout << n << endl;
		return 0;
	}
	if(s[1] == '1'){
		for(int i = 1;i <= m;i++){
			if(s[i] == '0'){
				cout << i - 1 << endl;
				return 0;
			}
		}
		cout << m << endl;
		return 0;
	}
	for(int i = 1;i <= m;i++){
		if(s[i] == '1'){
			cout << i - 1 + (n / 2) << endl;
			return 0;
		}
	}
	return 0;
}