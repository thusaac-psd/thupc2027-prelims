#include<bits/stdc++.h>
using namespace std;
int main(){
	int n;
	cin >> n;
	if(n%2==0){
		cout << n/2 << "\n";
		for(int i=2;i<=n/2;i++){
			cout << i << ' ' << n-i+1 << "\n";
		}
		cout << n/2+1 << ' ' << n << endl;
		string s;
		cin >> s;
		int a=-6,b;
		for(int i=n/2;i>=2;i--){
			if(s[i-2]=='1'){
				a=i;
				b=n-i+1;
				break;
			}
		}
		if(a==-6){
			a=1;
			b=n;
		}
		if(s[n/2-1]=='1'){
			cout << b << endl; 
		}
		else{
			cout << a << endl;
		}
	}
	else{
		cout << (n+1)/2 << "\n";
		for(int i=2;i<=(n+1)/2;i++){
			cout << i << ' ' << n-i+1 << "\n";
		}
		cout << (n)/2+1 << ' ' << n << endl;
		string s;
		cin >> s;
		int a=-6,b;
		for(int i=(n+1)/2;i>=2;i--){
			if(s[i-2]=='1'){
				a=i;
				b=n-i+1;
				break;
			}
		}
		if(a==-6){
			a=1;
			b=n;
		}
		if(s[(n+1)/2-1]=='1'){
			cout << b << endl; 
		}
		else{
			cout << a << endl;
		}
	}
	return 0;
}