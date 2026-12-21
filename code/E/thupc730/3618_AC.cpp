#include<bits/stdc++.h>
using namespace std;
int n;
int main(){
	cin >> n;
	int m = (n+1)/2;
	cout << m << '\n';
	for(int i = 1;i<=m;i++) cout << i << " " << i+m-1 << '\n';
	cout.flush();
	string s;
	cin >> s;
	int cnt = count(s.begin(),s.end(),'1');
	cout << ((s[0]=='1')?cnt:(2*m-cnt)) << endl;
	return 0;
}