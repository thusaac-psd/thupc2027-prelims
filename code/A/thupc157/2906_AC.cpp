#include<bits/stdc++.h>
using namespace std;
int T,cnt[26];
signed main(){
	cin>>T;
	while(T--){
		memset(cnt,0,sizeof(cnt));
		string a,b;
		cin>>a>>b;
		for(auto x:a)cnt[x-'a']++;
		for(auto x:b)cnt[x-'a']++;
		int ok=1;
		for(int i=0;i<26;i++)
			if(cnt[i]&1)ok=0;
		cout<<ok;
	}
	return 0;
}