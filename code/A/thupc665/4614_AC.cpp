#include<bits/stdc++.h>
#define int long long
using namespace std;
int cnt[26];
string a,b,ans="";
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int T;cin >> T;
	while(T --){
		memset(cnt,0,sizeof(cnt));
		cin >> a >> b;
		for(int i = 0;i < a.size();i ++){
			cnt[a[i]-'a'] ++;
		}
		for(int i = 0;i < b.size();i ++){
			cnt[b[i]-'a'] --;
		}
		bool flag = true;
		for(int i = 0;i < 26;i ++){
			if(cnt[i] % 2 != 0)flag = false;
		}
		if(flag)ans += "1";
		else ans += "0";
	}
	cout << ans << endl;
	return 0;
}