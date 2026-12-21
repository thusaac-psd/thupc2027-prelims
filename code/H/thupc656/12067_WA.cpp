#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
const int maxn = 2e6 + 10;

ll a[maxn];//要减的 
ll b[maxn];//要加的 
ll val[maxn];
vector<int> edge[maxn];
int n;
ll dp[maxn];

void Init(){
	for(int i = 1; i <= n; i ++){
		a[i] = b[i] = 0;
		val[i] = 0;
		edge[i].clear();
		dp[i] = 0;
	}
}

void dfs(int x, int fa){
	
	ll sum = 0;
	ll bsum = 0;
	ll asum = 0;
	ll amax, amimax, bmax, bmimax;
	amax = amimax = bmax = bmimax = 0;
	int aid, bid;
	for(auto i : edge[x]){
		if(i == fa) continue;
		dfs(i, x);
		sum = sum + dp[i];
		asum += a[i];
		bsum += b[i];
		if(a[i] > amax){
			amimax = amax;
			aid = i;
			amax = a[i];
		}
		else if(a[i] > amimax){
			amimax = a[i];
		}
		if(b[i] > bmax){
			bmimax = bmax;
			bid = i;
			bmax = b[i]; 
		}
		else if(b[i] > bmimax){
			bmimax = b[i];
		}
	}
	
//	if(x == 2) cout << val[x];
	dp[x] = sum - asum + amax - bsum + bmax;
	if(val[x] >= amax){
		val[x] -= amax;
		a[x] += amax;
	}
	else{
		if(val[x] < amimax){
			val[x] -= amimax;
			a[x] += amimax;
		}
		else{
			a[x] += val[x];
			val[x] = 0;
		}
	}
	if(-val[x] >= bmax){
		val[x] += bmax;
		b[x] += bmax;
	}
	else{
		if(-val[x] < bmimax){
			val[x] += bmimax;
			b[x] += bmimax;
		}
		else{
			b[x] += -val[x];
			val[x] = 0;
		}
	}
	
	//if(x == 2) cout << amax << " " << val[x] << endl;
	dp[x] += abs(val[x]);
	if(val[x] > 0) a[x] += val[x];
	else b[x] += -val[x];
	
}

void solve(){
	
	cin >> n;
	
	Init();
	
	for(int i = 1; i <= n; i ++){
		cin >> val[i];
	}
	
	for(int i = 1; i <= n - 1; i ++){
		int u, v;
		cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	
	dfs(1, 0);
//	for(int i = 1; i <= n; i ++){
//		cout << dp[i] << " " << val[i] << " " << a[i] << " " << b[i] << endl; 
//	}
	
	cout << dp[1] << endl;
			
}

int main(){

	int t;
	cin >> t;
	while(t --) solve();

	return 0;
}
