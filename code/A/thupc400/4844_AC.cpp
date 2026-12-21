#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=1e6+5;
string a,b;
int T,n,m,cnt[26];
signed main(){
	cin.tie(0)->sync_with_stdio(false);
	cin>>T;
	while(T--)
	{
		cin>>a>>b;
		n=a.size(),m=b.size();
		a=" "+a,b=" "+b;
		for(int i=0;i<26;++i)
		cnt[i]=0;
		for(int i=1;i<=n;++i)
		cnt[a[i]-'a']++;
		for(int i=1;i<=m;++i)
		cnt[b[i]-'a']--;
		bool t=1;
		for(int i=0;i<26;++i)
		if(cnt[i]%2) t=0;
		cout<<(t?1:0);
	}
	return 0;
}