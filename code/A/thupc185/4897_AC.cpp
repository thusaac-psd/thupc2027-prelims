#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
	ll T;
	cin >> T;
	while(T--){
		string a, b;
		cin >> a >> b;
		ll n = a.size(), m = b.size();
		if((n & 1) != (m & 1)){
			cout << 0;
			continue;
		}
		vector<ll> cnt(130, 0);
		for(auto ch : a){
			cnt[ch]++;
		}
		bool flag = 0;
		for(auto ch : b){
			cnt[ch]++;
		}
		for(char i = 'a'; i <= 'z'; i++){
			if(cnt[i] & 1){
				flag = 1;
				break;
			}
		}
		cout << 1-flag;
	}
	return 0;
}