#include<bits/stdc++.h>
using namespace std;
int tt,cnt[27],cnt2[27];
string s,t;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>tt;
	while(tt--){
		cin>>s>>t;
		int len=s.size(),len2=t.size();
		memset(cnt,0,sizeof(cnt));
		memset(cnt2,0,sizeof(cnt2));
		for(int i=0;i<len;i++)cnt[s[i]-'a']++;
		for(int i=0;i<len2;i++)cnt2[t[i]-'a']++;
		bool flag=0;
		for(int i=0;i<26;i++){
			if(abs(cnt[i]-cnt2[i])%2){
				cout<<'0';
				flag=1;
				break;
			}
		}
		if(!flag)cout<<'1';
	}
}