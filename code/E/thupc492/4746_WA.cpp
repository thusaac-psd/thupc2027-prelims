#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n;

int main(){
	cin >> n;
	cout << n-1 << '\n';
	cout.flush();
	for(int i=1;i<n;i++){
		cout << i << ' ' << i << '\n';
		cout.flush();
	}
	string s="";
	cout.flush();
	cin >> s;
	bool p=1;
	for(int i=0;i<s.size();i++){
		if(s[i]=='1'){
			p=0;
			break;
		}
	}
	if(p)s=s+'1';
	else s=s+'0';
	cout << s << '\n';
	return 0;
}