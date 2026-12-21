#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int n;
int main(){
	cin >> n;
	cout << (n + 1) / 2 << endl;
	for(int i = 1; i <= (n + 1) / 2; i++)
		cout << i << ' ' << n - (n + 1) / 2 - 1 + i << endl;
	string s; cin >> s;
	int fl = 1;
	for(char i: s) fl &= i == '0';
	if(fl) return cout << n << endl, 0;
	int l = 0;
	while(l < s.size() - 1 && s[l + 1] == s[0]) l++;
	cout << (s[0] == '0'? l + n - (n + 1) / 2 + 1: l + 1) << endl;
	return 0;
}