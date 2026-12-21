#include<bits/stdc++.h>
using namespace std;
int cnt[26];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0); 
	int T;
	cin>>T;
	while(T--){
		for(int i=0;i<26;i++){
			cnt[i]=0;
		}
		string s,t;
		cin>>s>>t;
		for(auto i:s){
			cnt[i-'a']++;
		}
		for(auto i:t){
			cnt[i-'a']++;
		}
		int ans=1;
		for(int i=0;i<26;i++){
			if(cnt[i]%2==1){
				ans=0;
			}
		}
		cout<<ans;
	}
} 