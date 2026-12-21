#include<bits/stdc++.h>
#define int long long
#define eb emplace_back
#define mp make_pair
#define DEBUG
using namespace std;
using pii = pair<int, int>;
using piii = pair<int, pii>;
using piiii = pair<pii, pii>;
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;
const int P = 998244353;const i64 inf = 0x3f3f3f3f3f3f3f3f;
namespace azus{
	int n;
	int main(){
		cin >> n;
		cout << (n + 1) / 2 << "\n";
		int l = 1, r = (n + 1) / 2;
		while(r <= n - (!(n & 1))){
			cout << l << " " << r << "\n";
			l ++, r ++;
		}
		string s;
		cout.flush();
		cin >> s;
		int i = 1;
		s = " " + s;
		l = 1, r = (n + 1) / 2;
		// if(n == 2 && s[1] == '1'){
		// 	cout << "1\n";
		// 	cout.flush();
		// 	return 0;
		// } else {
		// 	if(n == 2 && s[1] == '0'){
		// 		cout << "2\n";
		// 		cout.flush();
		// 		return 0;
		// 	}
		// }
		if(s[1] == '1'){
			int ans = -1;
			for(int i = 1; i <= (n + 1) / 2; i ++){
				if(s[i] == '0'){
					ans = i - 1; break;
				}
			}
			if(ans == -1){
				cout << (n + 1) / 2 << "\n";
			} else {
				cout << ans << "\n";
			}
		} else {
			int ans = -1;
			for(int i = 1; i <= (n + 1) / 2; i ++){
				if(s[i] == '1'){
					ans = (i + (n + 1) / 2 - 1);
					break;
				}
			}
			if(ans == -1){
				cout << n << "\n";
			} else {
				cout << ans << "\n";
			}
		}
		cout.flush();
		return 0;
	}
}
signed main(){
#ifndef DEBUG
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
#endif
	int T = 1;
	while(T --)
		azus::main();
	return 0;
}