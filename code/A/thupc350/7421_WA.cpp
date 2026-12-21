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
		for(int i=0;i<26;i++) ans+=abs(cnt[i]);
		cout<<(ans%2==0);
	}
	return 0;
}

