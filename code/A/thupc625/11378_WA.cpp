#include<bits/stdc++.h>
using namespace std;//T1好像是唐题 
int t;
string s[2];
int a[30][2];
inline void solve(){
	cout<<(s[0].size()%2==s[1].size()%2);
}
int main(){
	cin>>t;
	while(t--){
		cin>>s[0]>>s[1];
		solve();
	}
	return 0;
}