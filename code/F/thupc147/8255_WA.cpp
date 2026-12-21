#include<bits/stdc++.h>

using namespace std;

#define endl '\n'
using ll=long long;
const int P=60;
const int Q=40;
const int N=2e5+9;
const ll inf=1e18;

map<ll,int> m2,m3;
int cur[Q+9],mv[Q+9],n;
vector<int> c[P+9][Q+9];
ll a[N];

inline void Solve(){
	for(int i=0;i<P;i++){
		for(int j=0;j<Q;j++) c[i][j].clear();
	}
	
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];

	ll sum=accumulate(a+1,a+n+1,0ll);
	for(int i=1;i<=n;i++){
		if(sum%a[i]) return cout<<"No"<<endl,void();
		if(!m2.count(sum/a[i])) return cout<<"No"<<endl,void();
		c[m2[sum/a[i]]][m3[sum/a[i]]].push_back(i);
	}

	// cerr<<" @ "<<n<<endl;
	vector<vector<int>> ans;
	for(int i=P-1;i;i--){
		// cerr<<" # "<<i<<endl;
		cur[Q]=0;
		for(int j=0;j<Q;j++) cur[j]=c[i][j].size(),mv[j]=0;
		// for(int j=0;j<Q;j++) cerr<<cur[j]<<' ';cerr<<endl;
		for(int j=0;j<Q;j++){
			if(cur[j]<-n) return cout<<"No"<<endl,void();
			if(cur[j]<0) cur[j+1]+=cur[j]*3,mv[j]-=cur[j],cur[j]=0;
			if(cur[j]&1) cur[j+1]-=3,mv[j]++,cur[j]++;
		}
		// cerr<<" ? "<<endl;
		// for(int j=0;j<Q;j++) cerr<<cur[j]<<'/'<<mv[j]<<' ';cerr<<endl;
		if(cur[Q]<0) return cout<<"No"<<endl,void();
		for(int j=Q-2;~j;j--){
			while(mv[j]--){
				vector<int> v(c[i][j+1].end()-3,c[i][j+1].end());
				c[i][j+1].erase(c[i][j+1].end()-3,c[i][j+1].end());
				ans.push_back(v);
				c[i][j].push_back(v[0]);
			}
		}
		// cerr<<" ? "<<endl;
		for(int j=0;j<Q;j++){
			while(c[i][j].size()){
				vector<int> v(c[i][j].end()-2,c[i][j].end());
				c[i][j].erase(c[i][j].end()-2,c[i][j].end());
				ans.push_back(v);
				c[i-1][j].push_back(v[0]);
			}
		}
	}
	for(int j=Q-1;j;j--){
		while(c[0][j].size()>=3){
			vector<int> v(c[0][j].end()-3,c[0][j].end());
			c[0][j].erase(c[0][j].end()-3,c[0][j].end());
			ans.push_back(v);
			c[0][j-1].push_back(v[0]);
		}
		if(c[0][j].size()) return cout<<"No"<<endl,void();
	}

	cout<<"Yes"<<endl;
	cout<<ans.size()<<endl;
	for(auto &v:ans){
		cout<<v.size()<<' ';for(int x:v) cout<<x<<' ';cout<<endl;
	}
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);

	ll x=1;
	for(int i=0;i<P;i++){
		ll y=x;
		for(int j=0;j<Q;j++){
			m2[y]=i,m3[y]=j;
			y*=3;
			if(y>inf) break ;
		}
		x*=2;
	}

	int T;
	cin>>T;
	while(T--) Solve();

	return 0;
}