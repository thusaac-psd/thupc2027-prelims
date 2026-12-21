#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
	int n;
	cin>>n;
	int m=n;
	cout<<m<<"\n";
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+1<<"\n";
	}
	string s;
	cin>>s;
	if(s[0]=='1'&&s[1]=='0') cout<<1;
	for(int i=0;i<s.size();i++){
		if(s[i]=='1'&&s[i+1]=='1'){
			cout<<i+2;
			break;
		}
	}
	return 0;
} 