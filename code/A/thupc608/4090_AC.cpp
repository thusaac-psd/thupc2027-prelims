#include<bits/stdc++.h>
using namespace std;
int T,bucs[30],buct[30];
string s,t;
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--){
		cin>>s>>t;
		if(s.size()%2!=t.size()%2){
			cout<<0;
			continue;
		}
		for(int i=0;i<26;i++) bucs[i]=buct[i]=0;
		for(int i=0;i<s.size();i++){
			int now=s[i]-'a';
			bucs[now]++;
		}
		for(int i=0;i<t.size();i++){
			int now=t[i]-'a';
			buct[now]++;
		}
		bool flag=true;
		for(int i=0;i<26;i++){
			bucs[i]%=2,buct[i]%=2;
			if(bucs[i]!=buct[i]){
				flag=false;
				break;
			}
		}
		if(flag) cout<<1;
		else cout<<0;
	}
	return 0;
}
/*
10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a
*/