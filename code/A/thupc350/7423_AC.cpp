#include<bits/stdc++.h>
using namespace std;
int T,cnt[26];
string a,b;
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>a>>b;
		memset(cnt,0,sizeof(cnt));
		for(int i=0;i<a.size();i++) cnt[a[i]-'a']++;
		for(int i=0;i<b.size();i++) cnt[b[i]-'a']--;
		int ans=0;
		for(int i=0;i<26;i++) ans+=(abs(cnt[i])%2);
		if(ans) cout<<0;
		else cout<<1;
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