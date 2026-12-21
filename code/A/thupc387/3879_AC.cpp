#include<bits/stdc++.h>
using namespace std;
int t,cnt[31],tot[31];
string a,b,ans;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		memset(cnt,0,sizeof cnt);
		memset(tot,0,sizeof tot);
		for(auto i:a)cnt[i-'a'+1]++;
		for(auto i:b)tot[i-'a'+1]++;
		bool flg=1;
		for(int i=1;i<=26;i++)
		if(cnt[i]%2!=tot[i]%2)flg=0;
		if(flg)ans+='1';
		else ans+='0';
	}
	cout<<ans;
	return 0;
}