#include<bits/stdc++.h>
using namespace std;
int T,n,m,fl,s[26];
string a,b;
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	for(cin>>T;T--;){
		cin>>a>>b,fl=1,n=a.size(),m=b.size();if((n^m)&1){cout<<0;continue;}
		for(int i=0;i<n;i++)s[a[i]-97]^=1;
		for(int i=0;i<m;i++)s[b[i]-97]^=1;
		for(int i=0;i<26;i++)fl&=!s[i],s[i]=0;
		cout<<fl;
	}
	return 0;
}