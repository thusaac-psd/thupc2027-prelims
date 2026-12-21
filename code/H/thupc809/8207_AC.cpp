#include <bits/stdc++.h>
using namespace std;
#define ll long long
int t, n, p, x, y, h[2000010], a[2000010];
ll f[4000010][8];
struct node{
	int x, y, next;
}d[4000010];
void add(int x, int y){
	d[++p].y = y, d[p].next = h[x], h[x] = p;
}
void dfs(int x, int fa){
	ll tmp[8], tmpp[8];
	for (int i=0; i<=7; i++) tmp[i] = -1e18;
	tmp[1] = -a[x], tmp[2] = 0, tmp[4] = a[x];
	for (int i=h[x]; i; i=d[i].next){
		int y = d[i].y;
		if (y == fa) continue;
		dfs(y, x);
		for (int j=0; j<=7; j++) tmpp[j] = tmp[j], tmp[j] = -1e18;
		for (int j=0; j<=7; j++){
			for (int k=0; k<=7; k++){
				if ((j&4) && (k&4)) continue;
				if ((j&1) && (k&1)) continue;
				int to = j;
				if ((j&4) && (k&1)) to |= 2;
				if ((j&1) && (k&4)) to |= 2;
				if ((j&2) && (k&4)) to |= 4;
				if ((j&2) && (k&1)) to |= 1;
				tmp[to] = max(tmp[to], tmpp[j] + f[y][k]);
				
			}
		}
	}
	for (int i=0; i<=7; i++){
		f[x][i] = tmp[i];
	} 
//	printf ("now : %d\n", x);
//	for (int i=0; i<=7; i++){
//		printf ("%d : %lld\n", i, f[x][i]);
//	}
}
int main(){
	scanf ("%d", &t);
	while (t --){
		scanf ("%d", &n);
		p = 0;
		for (int i=1; i<=n; i++){
			scanf ("%d", &a[i]);
			h[i] = 0;
			for (int j=0; j<=8; j++){
				f[i][j] = -1e18;
			}
		}
		for (int i=1; i<n; i++){
			scanf ("%d%d", &x, &y);
			add(x, y); add(y, x);
		}
		dfs(1, 0);
		ll mx = 0;
		for (int i=0; i<=7; i++){
			mx = max(mx, f[1][i]);
		}
		printf ("%lld\n", mx);
	}
	return 0;
}
