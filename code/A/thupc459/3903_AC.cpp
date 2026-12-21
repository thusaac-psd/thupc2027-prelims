#include<bits/stdc++.h>
using namespace std;
#define int long long
#define inf 1e18
#define MOD 998244353
// #define MOD 1000000007
#define bint __int128
void solve()
{
	string A,B;
	cin>>A>>B;
	vector<int>cnta(26,0),cntb(26,0);
	for(int i=0;i<A.size();i++) cnta[A[i]-'a']++;
	for(int i=0;i<B.size();i++) cntb[B[i]-'a']++;
	for(int i=0;i<26;i++){
		if(abs(cnta[i]-cntb[i])&1){
			cout<<0;
			return;
		}
	}
	cout<<1;
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T=1;
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}