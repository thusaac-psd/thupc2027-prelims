#include<bits/stdc++.h>
using namespace std;

#define int long long
int n,k,m; 
string s;
signed main() {
	cin>>n;
	k=n/2; m=(n+1)/2;
	cout<<m<<'\n';
	for(int i=1;i<=m;i++) cout<<i+1<<" "<<i+k<<'\n';
	
	cin>>s;
	int ps;
	if(s[0]=='1') {
		int ct=0;
		while(ct<m&&s[ct]=='1') ct++;
		ps=ct+1;
	} else {
		int j=0;
		while(j<m&&s[j]=='0') j++;
		if(j==m) ps=1;
		else ps=j+1+k;
	}
	cout<<ps<<'\n';
	return 0;
} 