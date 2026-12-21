#include<bits/stdc++.h>
using namespace std;
int cnt1[26],cnt2[26];
int main(){
	ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
	int T;
	cin >> T;
	while(T--){
		string a,b;
		cin >> a >> b;
		for(int i=0;i<26;++i) cnt1[i]=cnt2[i]=0;
		for(char c:a) ++cnt1[c-'a'];
		for(char c:b) ++cnt2[c-'a'];
		bool tag=true;
		for(int i=0;i<26;++i) tag&=((cnt1[i]&1)==(cnt2[i]&1));
		cout << tag;
	}
	return 0;
}