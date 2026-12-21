#include<bits/stdc++.h>
using namespace std;
const int N = 1e6+7;
int T;
string s, t;
int cnt[26];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while(T--){
		cin >> s >> t;
		for(int i = 0; i < 26; i++) cnt[i] = 0;
		for(int i = 0; i < s.size(); i++) cnt[s[i]-'a']++;
		for(int i = 0; i < t.size(); i++) cnt[t[i]-'a']++;
		bool ans = true;
		for(int i = 0; i < 26; i++){
			if(cnt[i]&1){
				ans = false;
				break;
			}
		}
		cout << ans;
	}
	return 0;
}
