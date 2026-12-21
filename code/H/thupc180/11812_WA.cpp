#include <bits/stdc++.h>
using ll = long long;
using uint = unsigned int;
using ull = unsigned long long;
using namespace std;
const int N = 2e6 + 10;
int n; ll A[N], ans;
vector<int> tr[N];

ll res[N], mx[N], mns[N];

void DFS0(int u, int f) {
	mx[u] = max(0ll, A[u]); res[u] = 0;
	for (int v : tr[u]) if (v != f)
		DFS0(v, u), res[u] += res[v], mx[u] = max(mx[u], mx[v]);
	mns[u] = mx[u] - A[u];
	for (int v : tr[u]) if (v != f)
		res[u] += max(0ll, mns[v] - mns[u]);
}

ll fares[N], famx[N], famns[N];

void DFS1(int u, int f) {
	ll fst = max({0ll, A[u], famx[u]}), snd = 0;
	ll curres = fares[u];
	for (int v : tr[u]) if (v != f) {
		curres += res[v];
		if (mx[v] > fst) snd = fst, fst = mx[v];
		else snd = max(snd, mx[v]);
	}
	
	ll fstmns = fst - A[u], fstres = curres;
	for (int v : tr[u]) if (v != f)
		fstres += max(0ll, mns[v] - fstmns);
	if (f) fstres += max(0ll, famns[u] - fstmns);

	ans = min(ans, fstres + fst + fstmns);

	ll sndmns = snd - A[u], sndres = curres;
	for (int v : tr[u]) if (v != f)
		sndres += max(0ll, mns[v] - sndmns);
	if (f) sndres += max(0ll, famns[u] - sndmns);

	for (int v : tr[u]) if (v != f) {
		famx[v] = (mx[v] == fst ? snd : fst);
		famns[v] = (mx[v] == fst ? sndmns : fstmns);
		fares[v] = (mx[v] == fst ? sndres - max(0ll, mns[v] - sndmns) : fstres - max(0ll, mns[v] - fstmns));
	}
	for (int v : tr[u]) if (v != f) DFS1(v, u);
}

int main() {
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	int _; cin >> _;
	while (_ --) {
		cin >> n; 
		for (int i = 1; i <= n; i ++) cin >> A[i];
		for (int i = 1, u, v; i < n; i ++)
			cin >> u >> v, tr[u].push_back(v), tr[v].push_back(u);
		ans = 1e18;
		DFS0(1, 0); DFS1(1, 0);
		cout << ans << "\n";
		for (int i = 1; i <= n; i ++) 
			tr[i].clear(), famns[i] = mx[i] = fares[i] = famx[i] = mns[i] = res[i] = 0;
	}
	return 0;
}