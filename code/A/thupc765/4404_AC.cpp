#include<bits/stdc++.h>
using namespace std;
int T,cnt[30];
string A,B;
int check() {
	for(int i=0;i<26;i++) if(cnt[i]%2==1) return 0;\
	return 1; 
}
signed main() {
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>T; while(T--) {
		cin>>A>>B;
		for(int i=0;i<26;i++) cnt[i]=0;
		for(char c:A) cnt[c-'a']++;
		for(char c:B) cnt[c-'a']++;
		cout<<check();
	}
	return 0;
}