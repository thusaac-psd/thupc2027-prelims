#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,n,cnt[26],sum[26],pd;
string s;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> t;
	while(t--){
		cin >> s;
		n=s.size();
		for(int i=0;i<26;i++){
			cnt[i]=sum[i]=0;
		}
		for(int i=0;i<n;i++){
			cnt[s[i]-'a']++;
		}
		cin >> s;
		n=s.size();
		for(int i=0;i<n;i++){
			sum[s[i]-'a']++;
		}
		pd=1;
		for(int i=0;i<26 && pd;i++){
			if((cnt[i]&1)^(sum[i]&1)) pd=0;
		}
		cout<<pd;
	}
	return 0;
}