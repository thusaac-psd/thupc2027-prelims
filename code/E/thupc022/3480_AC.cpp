#include<bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef long long lr;
typedef unsigned long long ull;
typedef vector<int> vi;
constexpr int N=100100;
int n; string s;
void Solve()
{
	cin>>n; int m=n+1>>1;
	cout<<m<<endl;
	rep(i,1,m) cout<<i<<' '<<i+m-1<<endl;
	cin>>s; int ans=n,l=m+1,r=0;
	rep(i,1,m) if(s[i-1]=='1') l=min(l,i),r=i;
	if(r) ans=r==m? l-1+m:r;
	cout<<ans<<endl;
}
int main()
{
#ifdef LOCAL
	string fpre="test",isuf="in",osuf="out";
	assert(freopen((fpre+"."+isuf).c_str(),"r",stdin));
	assert(freopen((fpre+"."+osuf).c_str(),"w",stdout));
#endif
	ios::sync_with_stdio(0),cin.tie(0);
	int T=1;
	while(T--) Solve();
	return 0;
}