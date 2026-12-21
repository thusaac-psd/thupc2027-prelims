#include <bits/stdc++.h>
#define int long long
using namespace std;

int T;
namespace tymxz{
	string a,b;
	int cnt[2][26];
	void subt(){
		cin>>a>>b;
		for(int i=0;i<26;i++) cnt[0][i]=cnt[1][i]=0;
		for(int i=0;i<(int)a.size();i++) cnt[0][a[i]-'a']++;
		for(int i=0;i<(int)b.size();i++) cnt[1][b[i]-'a']++;
		for(int i=0;i<26;i++){
			cnt[0][i]%=2,cnt[1][i]%=2;
			if(cnt[0][i]!=cnt[1][i]){
				cout<<"0";
				return;
			}
		}
		cout<<"1";
	}
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--) tymxz::subt();
	return 0;
}
