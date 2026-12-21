#include <bits/stdc++.h>
using namespace std;
int n, m, cnt;
string s;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin >> n;
	m = (n+1)/2;
	cout << m << "\n";
	cout.flush();
	if(n&1){
		cout << "1 1\n";
		cout.flush();
		for(int i=2; i+n/2-1<=n; ++i){
			cout << i << " " << (i+n/2-1) << "\n";
			cout.flush();
		}
	}else{
		for(int i=2; i+n/2-1<=n; ++i){
			cout << i << " " << (i+n/2-1) << "\n";
			cout.flush();
		}
	}
	cin >> s;
	for(int i=0; i<m; ++i){
		if(s[i]=='1') ++cnt;
	}
	if(!cnt){
		cout << "1\n";
		cout.flush();
		return 0;
	} 
	if(s[0]=='1'){
		cout << (cnt+1) << "\n";
	}else{
		cout << (n-cnt+1) << "\n";
	}
	cout.flush();
	return 0;
}