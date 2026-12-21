#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l+r)>>1)
#define lowbit(x) ((x)&(-x))
#define all(x) (x).begin(),(x).end()
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define add(x,y) (x=((x+y>=mod)?(x+y-mod):(x+y)))
int const N=2e5+10;
int a[N];
vector<int>vc[65][65];
inline void solve(){
	int n,m=0,tot2=0,tot3=0;cin>>n;
	rep(i,1,n) cin>>a[i],m+=a[i];
	while (m%2==0) ++tot2,m/=2;
	while (m%3==0) ++tot3,m/=3;
	rep(i,1,n) if (a[i]%m) return cout<<"No\n",void();
	rep(i,1,n) a[i]/=m;
	rep(i,0,tot2) rep(j,0,tot3) vc[i][j].clear(); 
	rep(i,1,n){
		int x=0,y=0;
		while (a[i]%2==0) ++x,a[i]/=2;
		while (a[i]%3==0) ++y,a[i]/=3;
		if (x>tot2 || y>tot3) return cout<<"No\n",void();
		vc[x][y].push_back(i);
	}
	vector< vector<int> >ans;
	rep(i,0,tot2){
		rep(j,0,tot3-1){
			while (vc[i][j].size()>=3){
				int A=vc[i][j].back();
				vc[i][j].pop_back();
				int B=vc[i][j].back();
				vc[i][j].pop_back();
				int C=vc[i][j].back();
				vc[i][j].pop_back();
				ans.push_back({3,A,B,C});
				vc[i][j+1].push_back(A);
			}
		}
		if (i==tot2) break;
		rep(j,0,tot3)
			if (vc[i][j].size()%2) return cout<<"No\n",void();
			else{
				while (!vc[i][j].empty()){
					int A=vc[i][j].back();
					vc[i][j].pop_back();
					int B=vc[i][j].back();
					vc[i][j].pop_back();
					ans.push_back({2,A,B});
					vc[i+1][j].push_back(A);
				}
			}
	}
	rep(i,0,tot2) rep(j,0,tot3)
		if (i!=tot2 || j!=tot3){
			if (!vc[i][j].empty()) return cout<<"No\n",void();
		}
	cout<<"Yes\n"<<ans.size()<<'\n';
	for (auto k:ans){
		for (auto i:k) cout<<i<<' ';
		cout<<'\n';
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	int t=1;
	cin>>t;
	while (t--) solve();
//	cerr<<"Time:"<<(double)clock()/CLOCKS_PER_SEC<<"s\n";
	return 0;
}