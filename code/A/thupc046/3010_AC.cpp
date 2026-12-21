#include <bits/stdc++.h>
using namespace std;
#define int long long
int cnt[60];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0); 
	int t; cin>>t;
	while (t--){
		memset(cnt,0,sizeof(cnt));
		string a,b; cin>>a>>b;
		for (auto x:a){
			cnt[x-'a']++;
		}
		for (auto x:b){
			cnt[x-'a']++;
		}
		bool ok=1;
		for (int i=0; i<26; i++) ok&=(cnt[i]%2==0);
		cout<<ok;
	}
}