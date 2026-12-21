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
const int N=1e6+10;

int T;
char a[N],b[N];

signed main()
{
	ios::sync_with_stdio(0),cin.tie(0);
#ifdef WXQWQ
	freopen("in.in","r",stdin);
	// freopen("out.out","w",stdout);
#endif
	
	cin>>T;
	while(T--) {
		cin>>(a+1)>>(b+1);
		ull x=0,y=0;
		for(int i=1;a[i];i++) x^=(1llu<<a[i]);
		for(int i=1;b[i];i++) y^=(1llu<<b[i]);
		cout<<(x==y);
	}

	cerr<<"\n"<<clock()*1.0/CLOCKS_PER_SEC<<"s\n"; 
	return 0;
}