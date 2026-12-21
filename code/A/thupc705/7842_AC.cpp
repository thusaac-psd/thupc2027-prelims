#include<bits/stdc++.h>
using namespace std;
int T;
string a,b;
int cnt[30];
int main(){
	ios::sync_with_stdio(false);cin.tie(0);
	cin>>T;
	while(T--){
		cin>>a>>b;
		int n = a.length(),m = b.length(),ans = 1;
		if(abs(n-m)%2){
			cout<<0;
			continue;
		}
		for(int i = 0;i < 27;i++) cnt[i] = 0;
		for(int i = 0;i < n;i++){
			cnt[a[i]-'a']++;
		}
		for(int i = 0;i < m;i++){
			cnt[b[i]-'a']--;
		}
		for(int i = 0;i < 27;i++){
			if(abs(cnt[i]%2)){
				ans = 0;
				break;
			}
		}
		cout<<ans;
	}
	return 0;
} 