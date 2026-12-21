#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m;
string s;
signed main(){
//	ios::sync_with_stdio(false);
//	cin.tie(0);
//	cout.tie(0);
	cin>>n;
	m=n/2+n%2;
	cout<<m<<"\n";
	cout<<1<<" "<<m<<"\n";
	int l=2,r=n-1;
	while(l<=r){
		cout<<l<<" "<<r<<"\n";
		++l;
		--r;
	}
	fflush(stdout);
	cin>>s;
	s=" "+s;
	bool t=s[1]-'0';
	for(int i=2;i<=m;++i){
		if(s[i]=='0'){
			if(t) cout<<i-1;
			else cout<<n-i+2;
			return 0;
		}
	}
	if(t) cout<<m;
	else cout<<m+1;
	fflush(stdout);
	return 0;
}