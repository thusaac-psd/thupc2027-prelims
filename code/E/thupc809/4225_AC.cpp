#include <bits/stdc++.h>
using namespace std;
int n, m;
char s[100010];
struct node{
	int l, r;
};
int main(){
	cin >> n;
	cout << (n+1) / 2 << "\n";
	m = (n+1) / 2;
	int l1 = 1, r1 = n/2, l2 = n/2+1, r2 = n;
	cout << l1 << " " << r1 << "\n";
	for (int i=1; i<=r2-l2; i++){
		cout << r1-i+1 << " " << l2+i-1 << "\n";
	}
	cout.flush();
	scanf ("%s", s+1);
	int pos = m+1;
	for (int i=2; i<=m; i++){
		if (s[i] == '1'){
			pos = i;
			break;
		}
	}
	pos -= 2;
	if (s[1] == '0'){
		cout << l2 + pos << "\n";
	}
	else{
		cout << r1 - pos << "\n";
	}
	cout.flush();
	return 0;
}
