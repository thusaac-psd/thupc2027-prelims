#include <bits/stdc++.h>
using namespace std;
int num[26];
int main(){
	int T;
	cin>>T;
	while(T--){
		memset(num,0,sizeof(num));
		int ans1=0,ans2=0;
		string a,b;
		cin>>a>>b;
		for(int xs=0;xs<a.size();xs++){
			num[a[xs]-'a']++;
		}
		for(int xs=0;xs<b.size();xs++){
			num[b[xs]-'a']--;
		}
		bool p=1; 
		for(int xs=0;xs<26;xs++){
			if(num[xs]%2)p=0;
		}
		if(p)cout<<1;
		else cout<<0;
	}
	return 0;
} 