#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
constexpr int maxn=2e5+10;
int ls,lt;
string s,t;
int k[33];
void solve()
{
	cin >> s >> t;
	ls=s.size(),lt=t.size();
	if (ls%2!=lt%2) return cout << "0",void();
	if (ls == 1 && lt == 1) return cout << "0",void();
	s=" "+s,t=" "+t;
	for (int i=0;i<26;i++) k[i]=0;
	for (int i=1;i<=ls;i++)
		k[s[i]-'a']++;
	for (int i=1;i<=lt;i++)
		k[t[i]-'a']--;
	for (int i=0;i<26;i++)
		if (abs(k[i])&1)
			return cout << "0",void();
	// int cnt=0;
	// for (int i=0;i<26;i++)
	// 	cnt+=k[i];
	// if (cnt>0) return cout << "0",void();
	cout << "1";
}
signed main()
{
	#ifdef LOCAL
	freopen("sample.in","r",stdin);
	freopen("sample.out","w",stdout);
	#endif
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int T;cin >> T;
	while (T--) solve();
	cout << endl;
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
a*/