#include<bits/stdc++.h>
using namespace std;
int _,x[30];
string s,t;
void cal(){
	cin>>s>>t;
	for(int i=0;i<s.size();i++) ++x[s[i]-'a'];
	for(int i=0;i<t.size();i++) ++x[t[i]-'a'];
	for(int i=0;i<26;i++)if(x[i]&1){cout<<0;return;}
	cout<<1;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>_;
	while(_--){
		cal();
		for(int i=0;i<26;i++) x[i]=0;
	}
	return 0;
}