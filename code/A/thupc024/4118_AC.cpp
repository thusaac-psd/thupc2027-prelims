#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
#define pii pair<int,int>
#define fir first
#define sec second
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;
string a,b,ans;

void solve()
{
	int c[26];
	memset(c,0,sizeof(c));
	cin>>a>>b;
	for(auto x:a)c[x-'a']^=1;
	for(auto x:b)c[x-'a']^=1;
	bool flag=1; 
	for(int i=0;i<26;i++)if(c[i])flag=0;
	ans+=char(flag+'0');	
}
signed main()
{
//	freopen("test.in","r",stdin);
//	freopen("test.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--)solve();
	cout<<ans<<'\n';
	return 0;
}
