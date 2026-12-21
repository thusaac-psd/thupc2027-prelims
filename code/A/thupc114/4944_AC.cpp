#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int Tu,n;
string s,t;
bool f,S[26],T[26];
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>Tu;
	for(;Tu--;){
		cin>>s>>t;
		n=s.length();for(int i=0;i<26;i++)S[i]=0;
		for(int i=0;i<n;i++)S[s[i]-'a']^=1;
		n=t.length();for(int i=0;i<26;i++)T[i]=0;
		for(int i=0;i<n;i++)T[t[i]-'a']^=1;
		f=1;for(int i=0;i<26;i++)f&=S[i]==T[i];
		cout<<f;
	}
	return 0;
}