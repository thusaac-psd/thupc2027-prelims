#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n;
	if(n==1) {
		cout<<0<<"\n";
		cout<<1;
		return 0;
	}
	if(n==2) {
		cout<<1<<"\n";
		cout<<1<<" "<<1<<"\n";
		cout.flush();
		int x;
		cin>>x;
		if(x==1) cout<<1;
		else cout<<2;
		return 0;
	}
	if(n==3) {
		cout<<2<<"\n";
		cout<<2<<" "<<3<<"\n";
		cout<<2<<" "<<2<<"\n";
		string s;
		cout.flush();
		cin>>s;
		if(s=="00") cout<<1;
		else if(s=="10") cout<<3;
		else cout<<2;
		return 0;
	}
	int ans=(n+1)/2;
	cout<<ans<<"\n";
	cout<<2<<" "<<3<<"\n";
	int l=1,r=3;
	for(int i=1;i<ans;i++) {
		l=min(n,l+2);
		r=min(n,r+2);
		cout<<l<<" "<<r<<"\n";
	}
	cout.flush();
	int pos=2;
	string s;
	cin>>s;
	bool f=false;
	for(int i=0;i<s.size();i++) {
		if(s[i]=='1') f=true;
	}
	if(f==false) {
		cout<<1;
		return 0;
	}
	for(int i=0;i<s.size()-1;i++) {
		if(s[i]=='1'&&s[i+1]=='0') {
			cout<<pos;
			return 0;
		}
		if(s[i]=='1'&&s[i+1]=='1') {
			cout<<pos+1;
			return 0;
		}
		pos+=2;
	}
	cout<<n;
	return 0;
}