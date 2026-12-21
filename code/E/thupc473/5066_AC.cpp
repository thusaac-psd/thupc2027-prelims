#include <iostream>
#include <string>
using namespace std;
int n,m;
string s;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> n;
	if(n&1){
		m=n/2+1;
		cout << m << "\n";
		cout.flush();
		for(int i = 1;i <= n-m+1;i++){
			cout << i << " " << i+m-1 << "\n";
			cout.flush();
		}
		cin >> s;
		s=" "+s;
		if(s[1]=='1' && s[m]=='1') cout << m;
		else if(s[1]=='1'){
			for(int i = 2;i <= m;i++){
				if(s[i]=='0'){
					cout << i-1;
					break;
				}
			}
		}
		else{
			for(int i = m-1;i >= 1;i--){
				if(s[i]=='0'){
					cout << i+m;
					break;
				}
			}
		}
		cout.flush();
	}
	else{
		m=n/2;
		cout << m << "\n";
		cout.flush(); 
		for(int i = 2;i <= n-m+1;i++){
			cout << i << " " << i+m-1 << "\n";
			cout.flush();
		}
		cin >> s;
		s=" "+s;
		if(s[1]=='0' && s[m]=='0') cout << 1;
		else if(s[1]=='1' && s[m]=='1') cout << m+1;
		else if(s[1]=='1'){
			for(int i = 2;i <= m;i++){
				if(s[i]=='0'){
					cout << i;
					break;
				}
			}
		}
		else{
			for(int i = m-1;i >= 1;i--){
				if(s[i]=='0'){
					cout << i+m+1;
					break;
				}
			}
		}
		cout.flush();
	}
	return 0;
}