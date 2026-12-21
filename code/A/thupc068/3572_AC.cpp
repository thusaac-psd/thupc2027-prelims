#include<bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i(a);i<=(b);++i)
#define req(i,a,b) for(int i(a);i>=(b);--i)
using namespace std;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin>>T;
	while(T--){
		string a,b;
		cin>>a>>b;
		map<char,int> mp;
		for(auto ch:a) mp[ch]++;
		for(auto ch:b) mp[ch]--;
		bool flag=true;
		for(auto &[p,v]:mp) flag&=(v%2==0);
		cout<<(flag?'1':'0');
	}
	return 0;
}
