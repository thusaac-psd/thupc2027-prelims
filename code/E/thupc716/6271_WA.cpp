#include<bits/stdc++.h>
using namespace std;

int main() {
    int n; 
	cin >> n;
	int m = (n + 1) / 2;
	cout << m << '\n';
	string s;
	for(int i = 1; i <= m; i++){
		int l, r;
		if(m == 1){
			l = 1, r = 1;
		}
		else if(i == 1){
			l = 1, r = 2;
		}
		else if(i == m){
			l = 2 * i - 2, r = 2 * i - 1;
		}
		else{
			l = 2 * i - 2, r = 2 * i;
		}
		cout << l << ' ' << r <<'\n';
	}
	cout.flush();
	cin >> s;
	int cnt = 0;
	int idx = -1;
	for(int i = 0; i < m; i++){
		if(s[i] == '1'){
			cnt ++;
			if(idx == -1){
				idx = i + 1;
			}
		}
	}
	int p;
	if(cnt == 0)  p = n;
	else if(cnt == 1){
		if(idx == 1) p = 1;
		else if(idx == m) p == 2*idx-1;
		else{
			p = 2*idx-1;
		}
	}
	else{
		p = 2 * idx;
	}	
	cout << p << '\n';
}