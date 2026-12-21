//不开long long见祖宗
#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
using namespace std;
const int N=2e5+5;
int q;
int cnt[30],cnt2[30];
string s,t;
string ans;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>q;
	while(q--){
		cin>>s>>t;
		bool flag=true;
		memset(cnt,0,sizeof cnt);
		memset(cnt2,0,sizeof cnt2);
		for(int i=0;i<s.size();i++)cnt[s[i]-'a']++;
		for(int i=0;i<t.size();i++)cnt2[t[i]-'a']++;
		for(int i=0;i<26;i++){
			if(cnt[i]%2!=cnt2[i]%2){
				flag=false;
				break;
			}
		}
		if(flag)ans+='1';
		else ans+='0';
	}
	cout<<ans;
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