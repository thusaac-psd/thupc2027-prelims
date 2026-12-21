#include<bits/stdc++.h>
#define int long long
using namespace std;
int tp[26];
string s,t;
vector<bool> ans;
void work() {
	cin>>s>>t;
	for(int i=0; i<26; i++) tp[i]=0;
	for(int i=0; i<s.size(); i++) tp[s[i]-'a']^=1;
	for(int i=0; i<t.size(); i++) tp[t[i]-'a']^=1;
	bool flag=1;
	for(int i=0; i<26; i++) flag&=!tp[i];
	ans.push_back(flag);
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	int T=1;
	cin>>T;
	while(T--) work();
	for(bool x:ans) cout<<x;cout<<"\n";
	return 0;
}