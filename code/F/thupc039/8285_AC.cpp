#include <bits/stdc++.h>
using namespace std;

const int MXN = 2e5 + 1;

int t, n;
long long a[MXN];
vector< int > c[60][40];
struct node{
	int op, x, y, z;
};
vector< node > ns;

long long read(){
	long long x = 0;
	char c = getchar();
	for(;c < '0' || c > '9';) c = getchar();
	for(;c >= '0' && c <= '9';c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
	return x;
}

int dfs(int x, int y){
	if(x < 0) return 0;
	if(c[x][y].size()){
		int res = c[x][y].back();
		c[x][y].pop_back();
		return res;
	}
	int i;
	for(i = 0;i < y;++i)
		if(c[x][i].size()) break;
	if(i < y){
		int res[3];
		res[0] = dfs(x, y - 1);
		if(res[0] == 0) return 0;
		res[1] = dfs(x, y - 1);
		if(res[1] == 0) return 0;
		res[2] = dfs(x, y - 1);
		if(res[2] == 0) return 0;
		sort(res, res + 3);
		ns.push_back({1, res[0], res[1], res[2]});
		return res[0];
	}
	int res[2];
	res[0] = dfs(x - 1, y);
	if(res[0] == 0) return 0;
	res[1] = dfs(x - 1, y);
	if(res[1] == 0) return 0;
	sort(res, res + 2);
	ns.push_back({0, res[0], res[1]});
	return res[0]; 
}

int main(){
	int i, j;
	for(t = read();t;--t){
		n = read();
		long long sum = 0;
		for(i = 1;i <= n;++i) sum += a[i] = read();
		int x = 0, y = 0;
		for(;sum % 2 == 0;sum /= 2) ++x;
		for(;sum % 3 == 0;sum /= 3) ++y;
		bool ok = 1;
		for(i = 0;i < 60;++i)
			for(j = 0;j < 40;++j) c[i][j].clear();
		for(i = 1;i <= n;++i){
			int X = 0, Y = 0;
			for(;a[i] % 2 == 0;a[i] /= 2) ++X;
			for(;a[i] % 3 == 0;a[i] /= 3) ++Y;
			if(a[i] != sum || X > x || Y > y){
				ok = 0;
				break;
			}
			c[X][Y].push_back(i);
		}
		if(!ok){
			puts("No");
			continue;
		}
		ns.clear();
		int res = dfs(x, y);
		if(res){
			printf("Yes\n%d\n", (int)ns.size());
			for(auto x : ns)
				if(x.op) printf("3 %d %d %d\n", x.x, x.y, x.z);
				else printf("2 %d %d\n", x.x, x.y);
		}
		else puts("No");
	}
	return 0;
}