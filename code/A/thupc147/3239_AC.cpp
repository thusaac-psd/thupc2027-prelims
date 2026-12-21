#include<bits/stdc++.h>

using namespace std;

inline void Solve(){
	string s,t;
	cin>>s>>t;

	int a=0,b=0;
	for(char c:s) a^=1<<c-'a';
	for(char c:t) b^=1<<c-'a';

	cout<<(a==b?'1':'0');
}

signed main(){
	int T;
	cin>>T;
	while(T--) Solve();

	return 0;
}