#include <bits/stdc++.h>

using namespace std;

int rd() {int x; cin>>x; return x;}

#define x first
#define y second
#define mp make_pair
#define pb emplace_back
#define upb upper_bound
#define lowb lower_bound
#define siz(x) (int)x.size()
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define all(x) begin(x),end(x)
#define fil(a,x) memset(a,x,sizeof(a))
#define ppcnt(x) __builtin_popcount(x)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
*/

typedef __int128 i128;
typedef long long LL;
typedef long double LD;
typedef unsigned long long ull;
typedef pair<int,int> PII;
typedef vector<int> VI;
typedef set<int>::iterator iter;
const int N=1e5+10;

int n;
char a[N];

void ans(int i) {
	cout<<i<<"\n";
	cout.flush();
	exit(0);
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0);
#ifdef WXQWQ
	freopen("in.in","r",stdin);
	// freopen("out.out","w",stdout);
#endif

	cin>>n;
	int len=n/2;
	vector<PII> vec;
	rep(i,2,n-len+1) vec.pb(mp(i,i+len-1));
	cout<<siz(vec)<<"\n";
	for(PII t:vec) cout<<t.x<<' '<<t.y<<"\n";
	cout.flush();
	cin>>a;
	if(a[0]=='1') {
		rep(i,0,siz(vec)-1) if(a[i+1]!='1') ans(2+i);
	} else if(a[siz(vec)-1]=='1') {
		rep(i,0,siz(vec)-1) if(a[i]=='1') ans(2+i+len-1);
	} else ans(1);

	cerr<<"\n"<<clock()*1.0/CLOCKS_PER_SEC<<"s\n"; 
	return 0;
}