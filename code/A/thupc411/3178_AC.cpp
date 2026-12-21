#include<bits/stdc++.h>
using namespace std;
int cnt[66];
signed main(){
	cin.tie(0); cout.tie(0);
	ios::sync_with_stdio(0);
	int T;
	cin>>T;
	while(T--){
		string s,t;
		cin>>s>>t;
		for(int i = 0;i < 26;i++) cnt[i] = 0;
		for(int i = 0;i < s.size();i++) cnt[s[i] - 'a']++;
		for(int i = 0;i < t.size();i++) cnt[t[i] - 'a']++;
		int flg = 1;
		for(int i = 0;i < 26;i++)
			if(cnt[i] & 1) flg = 0;
		cout<<flg;
	}
}
