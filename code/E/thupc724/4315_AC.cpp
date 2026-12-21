#include <bits/stdc++.h>
using namespace std;

int n,m,ans;
string s;

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> n;
	m = (n+1)/2;
	cout << m << "\n";
	for(int i = 1;i <= m;i++){
		int l = i+1;
		int r = min(n,m+i);
		cout << l << " " << r << "\n";
	}
	cout.flush();
	cin >> s;
	int l = -1,r = -1;
	for(int i = 0;i < m;i++){
		if(s[i] == '1'){
			if(l == -1) l = i;
			r = i;
		}
	}
	if(l == -1) ans = 1;
	else if(l == 0) ans = r+2;
	else ans = l+m+1;
	cout << ans << endl;
	cout.flush();
	return 0;
}