#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int a[N];
int main(){
	int n, m;
	cin >> n;
	if(n == 1 || n == 2) {
		cout << 1 << endl;
		m = 1;
	}
	else{
		m = (n + 1) / 2;
		cout << m << endl;
	}
	cout.flush();
	if(m == 1){
		cout << 1 << " " << 1 << endl;
	}
	else{
		cout << 1 << " " << (n + 1) / 2 << endl;
		cout.flush();
		cout << (n + 1) / 2 << " " << n - 1 << endl;
		cout.flush();
		for(int i = 2; i <= (n - 1) / 2; i ++){
			cout << i << " " << n - i << endl;
			cout.flush();
		}
		cout.flush();
	}
	string t;
	cin >> t; 
	for(int i = 1; i <= m; i ++){
		a[i] = t[i - 1] - '0';
	}
	if(m == 1){
		cout << (a[1] ? 1 : 2);
		return 0;
	}
	
	for(int i = 3; i <= m; i ++){
		if(!a[i]){
			if(a[1]) cout << i - 2;
			if(a[2]) cout << n - i + 2;
			return 0;
		}
	}
	if(a[1] && a[2]) cout << (n + 1) / 2;
	else if(a[1]) cout << (n + 1) / 2 - 1;
	else if(a[2]) cout << (n + 1) / 2 + 1;
	else cout << n;
	return 0;
}