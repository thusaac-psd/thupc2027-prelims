#include <bits/stdc++.h>
using namespace std;
#define FILE(x) freopen(x".in", "r", stdin);freopen(x".out", "w", stdout);
const int N = 2e6 + 5;
int T;
int n;
vector <int> e[N];
long long a[N], dp[N], faddd[N], fsub[N];
void dfs(int x, int fa){
	priority_queue <long long> qadd, qsub;
	int son = 0;
	for (int u : e[x]){
		if (u == fa){
			continue;
		}
		son++;
		dfs(u, x);
		dp[x] += dp[u];
		qadd.push(faddd[u]);
		qsub.push(fsub[u]);
	}
	if (!son){
		if (a[x] > 0){
			dp[x] = fsub[x] = a[x];
		} else {
			dp[x] = faddd[x] = -a[x];
		}
		return;
	}
	long long tmp = a[x], tmpadd = 0, tmpsub = 0;
	if (son == 1){
		faddd[x] = qadd.top();
		fsub[x] = qsub.top();
		tmp = a[x] + faddd[x] - fsub[x];
		if (tmp > 0){
			faddd[x] -= min(faddd[x], tmp);
		} else {
			fsub[x] -= min(fsub[x], -tmp);
		}
		tmp = a[x] + faddd[x] - fsub[x];
		if (tmp > 0){
			fsub[x] += tmp;
		} else {
			faddd[x] -= tmp;
		}
		dp[x] += abs(tmp);
	} else {
		tmpadd = qadd.top();
		qadd.pop();
		tmpadd -= qadd.top();
		faddd[x] = qadd.top();
		tmpsub = qsub.top();
		qsub.pop();
		tmpsub -= qsub.top();
		fsub[x] = qsub.top();
		tmp = a[x] + faddd[x] + tmpadd - fsub[x] - tmpsub;
		if (tmp > 0){
			tmpadd -= min(tmpadd, tmp);
		} else {
			tmpsub -= min(tmpsub, -tmp);
		}
		faddd[x] += tmpadd;
		fsub[x] += tmpsub;
		tmp = a[x] + faddd[x] - fsub[x];
		if (tmp > 0){
			fsub[x] += tmp;
		} else {
			faddd[x] -= tmp;
		}
		dp[x] += abs(tmp);
		while (!qadd.empty()){
			dp[x] -= qadd.top();
			qadd.pop();
		}
		while (!qsub.empty()){
			dp[x] -= qsub.top();
			qsub.pop();
		}
	}
	return;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int u, v;
	cin >> T;
	while (T--){
		cin >> n;
		for (int i = 1; i <= n; i++){
			cin >> a[i];
			dp[i] = faddd[i] = fsub[i] = 0;
			e[i].clear();
		}
		for (int i = 1; i < n; i++){
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1, 0);
		cout << dp[1] << "\n";
	}
	return 0;
}