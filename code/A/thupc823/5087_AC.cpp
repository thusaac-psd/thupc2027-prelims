#include<bits/stdc++.h>
using namespace std;
string s;
int main(){
	int t;
	cin>>t;
	while(t--){
		string a,b;
		cin>>a>>b;
		map<char,int> mp;
		for(int i=0;i<a.size();i++){
			mp[a[i]]++;
		}
		for(int i=0;i<b.size();i++){
			mp[b[i]]--;
		}
		bool flag=0;
		for(char ch='a';ch<='z';ch++){
			if(mp[ch]%2){
				s+='0';
				flag=1;
				break;
			}
		}
		if(!flag) s+='1';
	}
	cout<<s;
	return 0;
} 