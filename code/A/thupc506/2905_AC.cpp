#include<iostream>
#include<string>

using namespace std;

int tt, c1[26], c2[26]; string s, t;

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> tt;
	while(tt--){
		cin >> s >> t;
		for(int i = 0; i < s.size(); i++){
			c1[s[i]-'a']++;
		}
		for(int i = 0; i < t.size(); i++){
			c2[t[i]-'a']++;
		}
		bool fg = 1;
		for(int i = 0; i < 26; i++){
			if((c1[i]&1) != (c2[i]&1)) fg = 0;
			c1[i] = c2[i] = 0;
		}
		if(fg) cout << 1;
		else cout << 0;
	}
	return 0;
}