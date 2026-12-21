#include<bits/stdc++.h>
#define int long long
#define rep(i,l,r,x) for(int i=(l);i<=(r);i+=(x))
#define per(i,r,l,x) for(int i=(r);i>=(l);i-=(x))
#define pr pair<int,int>
#define fr first
#define sc second
using namespace std;
const int N=1e6+5,INF=1e18,MOD=1e9+7;
int n;
char c[N];
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	cout<<n<<endl;
	rep(i,1,n,1) {
		cout<<1<<' '<<i<<endl;
	}
	rep(i,1,n,1) {
		cin>>c[i];
	}
	rep(i,1,n,1) {
		if(c[i]=='1') {
			cout<<i<<endl;
			return 0;
		}
	}
	return 0;
}