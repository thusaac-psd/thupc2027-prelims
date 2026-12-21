#include<bits/stdc++.h>
using namespace std;
int T,cnt[26],amt[26];
string a,b;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>T;
	while(T--){
		cin>>a>>b;
		for(int i=0;i<a.length();i++) cnt[a[i]-97]++;
		for(int i=0;i<b.length();i++) amt[b[i]-97]++;
		bool fls=0;
		for(int i=0;i<26;i++) if(cnt[i]%2!=amt[i]%2) fls=1;
		if(fls) cout<<0;
		else cout<<1;
		for(int i=0;i<26;i++) cnt[i]=amt[i]=0;
	}
} 