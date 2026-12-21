#include <bits/stdc++.h>
#include <cassert>
using namespace std;
typedef long long ll;
typedef long double ld;
typedef unsigned int uint;
typedef unsigned long long ull;
const ll mod=998244353;
const ll inf=2e18;
int c;
ll s[200005];
pair<int,int> get(ll x){
	int c2=0,c3=0;
	while(x%2==0) x/=2,c2++;
	while(x%3==0) x/=3,c3++;
	if(x!=1) return make_pair(-1,-1);
	return make_pair(c2,c3);
}
ll t[64][40],f[64][40];
ll sum[64][40];
ll w[64][40];
vector<int>id[64][40];
int n,m;
ll R[64][40],U[64][40];
ll g[64][40];
vector<vector<int>>as;
void solve(){
	cin>>c;
	ll gg=0,sum=0;
	memset(t,0,sizeof(t)),memset(g,0,sizeof(g));
	for(int i=1;i<=c;i++) cin>>s[i],gg=__gcd(gg,s[i]),sum+=s[i];
	sum/=gg;
	if(c==1){cout<<"Yes\n0\n";return;}
	pair<int,int>tmp=get(sum);
	n=tmp.first,m=tmp.second;
	for(int i=0;i<=n;i++) for(int j=0;j<=m;j++) id[i][j].clear();
	for(int i=1;i<=c;i++){
		s[i]/=gg;
		tmp=get(s[i]);
		if(tmp.first==-1||tmp.first>n||tmp.second>m){cout<<"No\n",assert(1);return;}
		t[tmp.first][tmp.second]++,id[tmp.first][tmp.second].emplace_back(i);
	}
	g[n][m]=1;
	memset(R,0,sizeof(R)),memset(U,0,sizeof(U));
	// for(int i=0;i<=n;i++) for(int j=0;j<=m;j++) cout<<t[i][j]<<" \n"[j==m];
	for(int i=n;i>=0;i--){
		for(int j=0;j<=m;j++) f[i][j]=t[i][j];
		for(int j=0;j<=m;j++){
			ll tmp=min(g[i][j],t[i][j]);
			t[i][j]-=tmp;
			if(t[i][j]){
				if(j==m){cout<<"No\n",assert(1);return;}
				t[i][j+1]+=(t[i][j]-1)/3+1,R[i][j]=(t[i][j]-1)/3+1,t[i][j]=0;
			}
		}
		for(int j=m;j>=0;j--){
			g[i][j]=g[i][j]+R[i][j]*3,g[i][j+1]-=R[i][j],g[i][j]-=f[i][j];
		}
		for(int j=m;j>=0;j--) if(g[i][j]){
			if(i==0){cout<<"No\n",assert(1);return;}
			g[i-1][j]=g[i][j]*2,U[i-1][j]=g[i][j];
		}
	}
	as.clear();
	for(int i=0;i<=n;i++) for(int j=0;j<=m;j++){
		if(i==n&&j==m) continue;
		int tot=0;
		assert(R[i][j]*3+U[i][j]*2==id[i][j].size());
		while(R[i][j]--){
			as.push_back({id[i][j][tot],id[i][j][tot+1],id[i][j][tot+2]});
			id[i][j+1].emplace_back(min({id[i][j][tot],id[i][j][tot+1],id[i][j][tot+2]})),tot+=3;
		}
		while(U[i][j]--){
			as.push_back({id[i][j][tot],id[i][j][tot+1]});
			id[i+1][j].emplace_back(min(id[i][j][tot],id[i][j][tot+1])),tot+=2;
		}
	}
	cout<<"Yes\n";
	cout<<as.size()<<"\n";
	for(auto x:as){
		cout<<x.size();
		for(auto y:x) cout<<" "<<y;
		cout<<"\n";
	}
}
int main(){
	// freopen("test.in","r",stdin);
	// freopen("test.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	w[0][0]=1;
	for(int i=0;i<64;i++){
		for(int j=0;j<40;j++){
			if(i) w[i][j]=min(w[i-1][j]*2,inf);
			else if(j) w[i][j]=min(w[i][j-1]*3,inf);
		}
	}
	int Ca=1;
	cin>>Ca;
	while(Ca--)solve();
	return 0;
}