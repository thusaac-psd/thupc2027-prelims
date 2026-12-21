#include<bits/stdc++.h>
using namespace std;
string res;
int cnt1[30];
int cnt2[30];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);cout.tie(NULL);
	int t;
	cin>>t;
	while(t--){
		memset(cnt1,0,sizeof(cnt1));
		memset(cnt2,0,sizeof(cnt2));
		string a,b;
		cin>>a>>b;
		for(int i=0;i<a.length();i++) cnt1[a[i]-'a']++;
		for(int i=0;i<b.length();i++) cnt2[b[i]-'a']++;
		bool ok=true;
		for(int i=0;i<26;i++){
			if(cnt1[i]%2!=cnt2[i]%2) ok=false;
		}
		if(ok) res+='1';
		else res+='0';
	}
	cout<<res;
}