#include<bits/stdc++.h>
using namespace std;
signed main() {
	int n,m;
	cin >> n;
	m = (n+1)/2;
	cout<<m<<"\n";
	for(int l = 2,r = n-1; l <= r; l ++,r --) {
		cout<<l<<" "<<r<<"\n";
	}
	cout<<1<<" "<<(1+n)/2<<"\n"; 
	fflush(stdout);
	string s;
	cin >> s;
	int x = (n+1)/2;
	for(int i = 0; i < m-1; i ++)
	if(s[i] == '0') {
		x = i+1;
		break;
	}
	if(s[m-1] == '0') x = n+1-x;
	cout<<x<<"\n";
	return 0;
}