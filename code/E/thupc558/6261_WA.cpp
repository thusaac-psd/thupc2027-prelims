#include<bits/stdc++.h>
using namespace std;
int main() {
	int n;
	cin>>n;
	if(n==1) {
		cout<<"0\n1";
		return 0;
	}
	cout<<n/2+n%2<<'\n';
	for(int i=1;i<=n/2+n%2;i++)cout<<i<<' '<<i+n/2<<'\n',fflush(stdout);
	string s;
	cin>>s;
	if(s[0]=='1') {
		int ans=0;
		for(int i=0;i<s.size();i++) {
			if(s[i]=='0')break;
			ans++;
		}
		cout<<ans<<'\n';
		fflush(stdout);
	}
	else {
		int ans=n+1;
		for(int i=s.size()-1;i>=0;i--) {
			if(s[i]=='0')break;
			ans--;
		}
		cout<<ans<<'\n';
		fflush(stdout);
	}
}