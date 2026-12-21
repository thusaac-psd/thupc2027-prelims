#include <bits/stdc++.h>
using namespace std;
void ask(int l,int r){
	cout << l << " " << r << "\n";
	cout.flush();
}
int main(){
	int n;
	cin >> n;
	int x = (n+1)/2;
	cout << x << "\n";
	cout.flush();
	if(n%2 == 0){
		ask(1,n/2);
		for(int i = 2;i <= x;i++){
			ask(i,n-i+1);
		}
		string s;
		cin >> s;
		s = " " + s;
		if(n == 2){
			if(s[1] == '1'){
				cout << 1;
				cout.flush();
			}
			else{
				cout << 2;
				cout.flush();
			}
			return 0;
		}
		int ans = -1;
		for(int i = x;i >= 2;i--){
			if(s[i] == '1'){
				ans = i;
				break;
			}
		}
		if(ans == -1) ans = 1;
		if(s[1] == '0') ans = n-ans+1;
		cout << ans;
		cout.flush();
	}
	else{
		ask(1,n/2);
		for(int i = 1;i <= x-1;i++){
			ask(i,n-1-i+1);
		}
		string s;
		cin >> s;
		s = " " + s;
		int ans = -1;
		for(int i = x;i >= 2;i--){
			if(s[i] == '1'){
				ans = i-1;
				break;
			}
		}
		if(ans == -1){
			cout << n;
			cout.flush();
		}
		else{
			if(s[1] == '0') ans = n-1-ans+1;
			cout << ans;
			cout.flush();
		}
	}
	
	
	
	return 0;
} 