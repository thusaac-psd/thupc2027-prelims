#include<bits/stdc++.h>
#define int long long
using namespace std;
int sl1[30],sl2[30];
void solve(){
	string a,b;
	cin>>a>>b;
	for(int i=1;i<=26;i++) sl1[i]=sl2[i]=0;
	for(int i=0;i<a.length();i++){
		sl1[a[i]-'a'+1]++;
	}
	for(int i=0;i<b.length();i++){
		sl2[b[i]-'a'+1]++;
	}
	bool flg=1;
	for(int i=1;i<=26;i++){
		if(sl1[i]%2!=sl2[i]%2) flg=0;
	}
	cout<<flg;
}
signed main(){
    ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T=1;
	cin>>T;
	while(T--) solve();
	return 0;
}
