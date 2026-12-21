#include <bits/stdc++.h>
using namespace std;
int T,cnt[26];
string a,b;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		cin>>a>>b;
		for(int i=0;i<26;i++) cnt[i]=0;
		for(auto p:a) cnt[p-'a']++;
		for(auto p:b) cnt[p-'a']++;
		int f=1;
		for(int i=0;i<26;i++) if(cnt[i]%2) f=0;
		printf("%d",f);
	}
	return 0;
}
