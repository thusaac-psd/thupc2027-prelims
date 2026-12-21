#include<bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N = 4e5;
ll n, a[N + 5], b[N + 5], num = 0, f[61], g[40], Sum = 0;
pair<ll, ll> p[N + 5]; 
map<ll, vector<ll> > ma;
vector<ll> G[N + 5];
ll ct[64][64], tt[64][64], kt[64][64], sm[64][64];
ll sol(int x, int y) {
	if(sm[x][y] == 0) return -1;
	//cout << x << " " << y << "!!!" << endl;
	if(ct[x][y] > 0) { 
	  --ct[x][y];  //cout << "Input: 1" << endl;
		for(int j = 0; j <= y; ++j) --tt[x][j];
	  for(int j = 0; j <= x; ++j) --kt[j][y];
	  ++num; p[num] = {x, y};
		return num;
	}
	if(tt[x][y + 1] == 0 && kt[x + 1][y] == 0) {
		//cout << "Input: 2" << endl;
		p[++num] = {x, y}; ll rt = num;
		for(int z = 0; z < 2; ++z) {
			ll pp = ++num; G[rt].push_back(pp);
			for(int yy = 0; yy < 3; ++yy) {
				ll nn = sol(x + 1, y + 1);
				G[pp].push_back(nn); if(nn == -1) return -1;
			}
		}
		return rt;
	}
	if(tt[x][y + 1] > 0) {
		//cout << x << " " << y + 1 << " " << tt[x][y + 1] << "Input: 3" << endl;
		p[++num] = {x, y}; ll rt = num;
		for(int z = 0; z < 3; ++z) {
			ll nn = sol(x, y + 1);
			G[rt].push_back(nn);  if(nn == -1) return -1;
		}
		return rt;
	} else {
		//cout << "Input: 4" << endl;
		p[++num] = {x, y}; ll rt = num;
		for(int z = 0; z < 2; ++z) {
			ll nn = sol(x + 1, y);
			G[rt].push_back(nn);  if(nn == -1) return -1;
		}
		return rt;
	}
}
vector< vector<ll> > vv; 
ll dfs(ll x) {
	if(G[x].size() == 0) {
		ll vg = Sum / f[p[x].first] / g[p[x].second];
		//cout << vg << endl;
		int it = ma[vg].back(); ma[vg].pop_back();
		return it;
	}
	vector<ll> dd;
	for(auto y : G[x]) dd.push_back(dfs(y)); 
	sort(dd.begin(), dd.end());
  vv.push_back(dd);
	return dd[0];
}
void solve() {
	memset(ct, 0, sizeof(ct));
	memset(tt, 0, sizeof(tt));
	memset(kt, 0, sizeof(kt));
	memset(sm, 0, sizeof(sm)); 
	for(int i = 1; i <= num; ++i) G[i].clear();vv.clear();
	num = 0;
	cin >> n;  ma.clear(); Sum = 0;
	for(int i = 1; i <= n; ++i) {
		cin >> a[i];  Sum += a[i];
		if(ma.find(a[i]) == ma.end()) ma.insert({a[i], {}}); 
		ma[a[i]].push_back(i);
	}
	for(int i = 1; i <= n; ++i) {
		if(Sum % a[i] != 0) {
		  cout << "No" << endl; 
		  return; 
	  }
	  b[i] = Sum / a[i];
	  ll x = b[i], pp[2] = {0, 0};
	  while(x % 2 == 0) x /= 2, ++pp[0]; 
		while(x % 3 == 0) x /= 3, ++pp[1];
	  if(x > 1) { cout << "No" << endl; return; }
	  ++ct[pp[0]][pp[1]];
	}
//	for(int i = 0; i < 3; ++i) {
//		for(int j = 0; j < 3; ++j) cout << ct[i][j] << " ";
//		cout << endl;
//	}
	for(int i = 0; i < 63; ++i) {
		for(int j = 62; j >= 0; --j)
		tt[i][j] = tt[i][j + 1] + ct[i][j];
	}
	for(int j = 0; j < 63; ++j) {
		for(int i = 62; i >= 0; --i)
		kt[i][j] = kt[i + 1][j] + ct[i][j];
	}
	for(int i = 62; i >= 0; --i) 
	  for(int j = 62; j >= 0; --j) 
		sm[i][j] = sm[i][j + 1] - sm[i + 1][j + 1] + sm[i + 1][j] + ct[i][j];
	ll kk = sol(0, 0); bool op = 1;
	for(int i = 0; i < 63; ++i) 
	  for(int j = 0; j < 63; ++j) if(ct[i][j] > 0) op = 0;
	if(op && kk != -1) cout << "Yes" << endl;
	else {
		cout << "No" << endl; return;
	} 
//	for(int i = 1; i <= num; ++i) {
//		cout << i << endl;
//		for(auto x : G[i]) cout << x << " ";
//		cout << endl;
//	}
//	for(int i = 1; i <= num; ++i) 
//	  cout << p[i].first << " " <<p[i].second << endl;
	dfs(kk);
	cout << vv.size() << endl;
	for(auto x : vv) {
		cout << x.size() << " ";
		for(auto y : x) cout << y << " "; cout <<endl;
	}
}
int main() { 
//  freopen("merge.in", "r", stdin);
//	freopen("merge.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  f[0] = g[0] = 1;
  for(int i = 1; i < 61; ++i) f[i] = f[i - 1] * 2;
  for(int i = 1; i < 40; ++i) g[i] = g[i - 1] * 3; 
	int t; cin >> t;
	while(t--) solve();
	return 0;
}
/*
3
10
2 2 2 3 3 3 3 3 6 9
4
15 5 5 5 
12
2 2 3 3 4 4 6 9 9 9 9 12
*/