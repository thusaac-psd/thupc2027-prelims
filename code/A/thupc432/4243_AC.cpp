#include<bits/stdc++.h>
using namespace std;
#define int long long
int T;
int n,m;
string s;
string t;
int cnt[10005];
int ct[100005];

inline void solve(){ 
	for (int i=0;i<26;i++){
		cnt[i]=0;
		ct[i]=0;
	}
	cin>>s>>t;
	n=s.size();
	m=t.size();
	if ((n&1)!=(m&1)){
		cout<<0;
		return;
	}
	for (int i=0;i<n;i++){
		ct[(int)(s[i]-'a')]++;
	}
	for (int i=0;i<m;i++){
		cnt[(int)(t[i]-'a')]++;
	}
	int flag=0;
	for (int i=0;i<26;i++){
		if ((cnt[i]&1)!=(ct[i]&1)){
			flag=1;
		}
	}
	if (flag){
		cout<<0;
	}
	else{
		cout<<1;
	}
	return;
}



signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}


