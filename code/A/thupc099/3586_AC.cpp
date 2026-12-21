#include<bits/stdc++.h>
using namespace std;
int T,f;
string s,t;
map<char,int> mps,mpt;
int main(){
	cin>>T;
	while(T--){
		f=1;
		mps.clear(),mpt.clear();
		cin>>s>>t;
		for(int i=0;i<s.size();i++){
			mps[s[i]]++;
		}
		for(int i=0;i<t.size();i++){
			mpt[t[i]]++;
		}
		for(int i='a';i<='z';i++){
			if(mps[(char)i]%2!=mpt[char(i)]%2){
				f=0;
				break;
			}
		}
		cout<<f;
	}
}