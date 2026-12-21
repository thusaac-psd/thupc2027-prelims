#include <bits/stdc++.h>
using namespace std;
namespace yhy{
	int a[30],b[30];
	string s1,s2;
	inline void Solve() {
		cin>>s1>>s2;
		for(int i=0;i<s1.size();i++){ a[s1[i]-'a']++; }
		for(int i=0;i<s2.size();i++){ b[s2[i]-'a']++; }
		int flag=1;
		for(int i=0;i<26;i++){ 
			a[i]=a[i]&1;
			b[i]=b[i]&1;
			if(a[i]!=b[i]) flag=0; 
			a[i]=b[i]=0;
		}
		cout<<flag;
	}
	int main() {
		int T; cin>>T;
		while(T--) {
			Solve();
		}
		cout<<'\n';
		return 0;
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	yhy::main();
	return 0;
}