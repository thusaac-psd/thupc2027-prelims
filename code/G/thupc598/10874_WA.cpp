#include <bits/stdc++.h>
#define int long long
using namespace std;

struct edge{
	int x, w, id;
};

vector < edge > to[300010];
vector < edge > rev[300010];

int indeg[300010], oudeg[300010];
int vis[300010];
int cangt[300010];
int q[300010];
vector < int > qw;

int dfs(int now){
	//cout << "qw";
	vis[now] = 1;
	if (q[now]) cangt[now] = 1;
	for (int i = 0; i < to[now].size(); i++){
		if (vis[to[now][i].x]) continue;
		cangt[now] |= dfs(to[now][i].x);
	}
	return cangt[now];
}

bool cmp(int x, int y){
	return x < y;
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n, m;
	cin >> n >> m;
	for (int i = 1; i <= m; i++){
		int x, y, w;
		cin >> x >> y >> w;
		to[x].push_back({y, w, 0});
		rev[y].push_back({x, w, 0});
		rev[y][rev[y].size() - 1].id = to[x].size() - 1;
		to[x][to[x].size() - 1].id = rev[y].size() - 1;
		oudeg[x]++;
		indeg[y]++;
	}
	for (int i = 1; i <= n; i++){
		if (indeg[i] == oudeg[i] && indeg[i] == 1){
			//cout << "qw" << endl;
			int lst = rev[i][0].x;
			int nxt = to[i][0].x;
			to[lst][rev[i][0].id].x = nxt;
			to[lst][rev[i][0].id].w = min(to[lst][rev[i][0].id].w, to[i][0].w);
			
			rev[nxt][to[i][0].id].x = nxt;
			rev[nxt][to[i][0].id].w = to[lst][rev[i][0].id].w;
			
			to[lst][rev[i][0].id].id = to[i][0].id;
			rev[nxt][to[i][0].id].id = rev[i][0].id;
		}
	}
	int s, l;
	cin >> s >> l;
	for (int i = 1; i <= l; i++){
		int x;
		cin >> x;
		q[x] = 1;
	}
	dfs(s);
	int ans = 0;
	qw.clear();
	int awa = 0;
	for (int i = 1; i <= n; i++){
		for (int j = 0; j < to[i].size(); j++){
			if (cangt[to[i][j].x]) qw.push_back(to[i][j].w);
		}
		sort(qw.begin(), qw.end(), cmp);
		int sz = qw.size();
		//cout << sz << endl;
		for (int j = 0; j < sz - 1; j++){
			awa++;
			ans += qw[j];
		}
		qw.clear();
	}
	if (awa == 0){
		int mn = LONG_LONG_MAX;
		for (int i = 1; i <= n; i++){
			for (int j = 0; j < to[i].size(); j++){
				if (cangt[to[i][j].x]) qw.push_back(to[i][j].w);
			}
			sort(qw.begin(), qw.end(), cmp);
			int sz = qw.size();
			for (int j = 0; j < sz; j++){
				mn = min(mn, qw[j]);
			}
			qw.clear();
		}
		ans = mn;
	}
	cout << ans << endl;
	return 0;
} 
/*
2 1
1 2 1
1 1
2

2 2
1 2 7
2 1 3
1 1
2

5 4
1 2 4
1 3 7
1 4 100
4 5 100
1 2
2 3
*/