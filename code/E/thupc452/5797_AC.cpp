#include <bits/stdc++.h>
using namespace std;
const int N=1e6+6;
int n,m;
string s;
int main() {
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++) cout<<i<<' '<<i+m-1<<endl;
	cin>>s;
	s=" "+s;
	if(s[1]=='1') {
		int p=m+1;
		for(int i=1;i<=m;i++) if(s[i]=='0') p=min(p,i);
		cout<<p-1<<endl;
	} else {
		int p=m+1;
		for(int i=1;i<=m;i++) if(s[i]=='1') p=min(p,i);
		cout<<p+m-1<<endl;
	}
	return 0;
}