#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define mpi make_pair
#define fi first
#define se second
#define lb(x) (x&-x)
using namespace std;
const double eps=1e-4;
const int maxn=2e5+10;
const int maxm=1e6+10;
const int INF=1e18;
const int mod=1e9+7;
int T,t[26];
string a,b;
void solve()
{
	cin >> a >> b;
	if (a.size()%2!=b.size()%2){cout << "0";return;}
	for (int i=0;i<26;i++) t[i]=0;
	for (auto ch:a) t[ch-'a']++;
	for (auto ch:b) t[ch-'a']--;
	for (int i=0;i<26;i++) if (t[i]%2==1){cout << "0";return;}
	cout << "1";
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> T;
	while (T--) solve();
	return 0;
}