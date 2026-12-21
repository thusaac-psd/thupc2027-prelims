#include<bits/stdc++.h>
using namespace std;
const int N = 1000010;
namespace cza{
	int T;
	char a[N], b[N];
	int n, m;
	int tonga[N], tongb[N];
	int main(){
		ios::sync_with_stdio(0), cin. tie(0), cout. tie(0);
		cin >> T;
		while(T--){
			cin >> (a + 1);
			cin >> (b + 1);
			n = strlen(a + 1), m = strlen(b + 1);
			for(int i = 0; i < 26; i++){
				tonga[i] = tongb[i] = 0;
			}
			for(int i = 1; i <= n; i++){
				tonga[a[i] - 'a']++;
			}
			for(int i = 1; i <= m; i++){
				tongb[b[i] - 'a']++;
			}
			int ans = 1;
			for(int i = 0; i < 26; i++){
				if((tonga[i] & 1) != (tongb[i] & 1)){
					ans = 0;
					break;
				}
			}
			cout << ans;
		}
		return 0;
	}
}
signed main(){
	return cza::main();
}