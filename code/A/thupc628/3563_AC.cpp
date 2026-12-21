#include<bits/stdc++.h>
#define I_don_t_want_to_AFO int main()
#define I_want_to_study_OI_forever return 0;
using namespace std;
int cnt1[26],cnt2[26];
void solve(){
	for(int i=0;i<26;i++){
		cnt1[i]=0;
		cnt2[i]=0;
	}
	string s,t;
	cin>>s>>t;
	for(int i=0;i<s.size();i++){
		cnt1[s[i]-'a']++;
	}
	for(int i=0;i<t.size();i++){
		cnt2[t[i]-'a']++;
	}
	for(int i=0;i<26;i++){
		if((cnt1[i]%2)!=(cnt2[i]%2)){
			cout<<0;
			return;
		}
	}
	cout<<1;
}
I_don_t_want_to_AFO{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int _=1;
	cin>>_;
	while(_--){
		solve();
	}
	I_want_to_study_OI_forever
}

