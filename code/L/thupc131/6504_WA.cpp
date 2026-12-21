#include<bits/stdc++.h>
using namespace std;

#define MAXN 2005
#define pb push_back
#define mo 1000000007

int dis[2005][2005];
vector<int>v[MAXN];
int a[MAXN],n,k;
int pw[MAXN];
bitset<MAXN>b[MAXN],c[MAXN],r;

void dfs(int x,int ls,int s,int h) {
	dis[s][x] = h;
	for(auto y:v[x])
	if(y != ls) {
		dfs(y,x,s,h+1);
	}
}

signed main() {
	int T;
	cin >> T;
	pw[0] = 1;
	for(int i = 1; i < MAXN; i ++)
		pw[i] = (pw[i-1]<<1)%mo; 
	while(T --) {
		cin >> n >> k;
		for(int i = 1; i <= n; i ++) {
			v[i].clear();
			b[i] = r;
			c[i] = r;
			for(int j = 1; j <= n; j ++) {
				dis[i][j] = 0;
			}
		}
		
		for(int i = 1; i < n; i ++) {
			int x,y;
			cin >> x >> y;
			v[x].pb(y);
			v[y].pb(x);
		}
		for(int i = 1; i <= n; i ++)
			cin >> a[i];
		for(int i = 1; i <= n; i ++)
			dfs(i,0,i,0);
		for(int i = 1; i <= n; i ++)
			for(int j = 1; j <= n; j ++)
			if(j != i) {
				if(a[j] > a[i] || a[j]==a[i] && j > i) {
					if(dis[i][j]+k == a[j]-a[i])
						b[i][j] = 1;
				} else {
					if(dis[i][j]+k == a[i]-a[j])
						c[i][j] = 1;
				}
			}
		int ans = 0;
		for(int i = 1; i <= n; i ++)
			for(int j = 1; j <= n; j ++)
			if(a[j] > a[i] || a[j] == a[i] && j > i) {
				if(dis[i][j]+k == a[j]-a[i]) {
					int t = (b[i]&c[j]).count();
				//	cout<<i<<" "<<j<<" "<<t<<"?\n";
					/*for(int w = 1; w <= n; w ++)
						cout<<r[w];
					cout<<"\n";*/
					ans = (ans+pw[t]);
					if(ans >= mo) ans -= mo;
				}
			}
		ans = (ans+n)%mo;
		cout<<ans<<"\n"; 
		/*
		int cnt = 0; 
		for(int i = 1; i < (1<<n) ; i ++) {
			bool fl = 1;
			for(int x = 1; x <= n; x ++)
			if(i&(1<<(x-1))) {
 				for(int y = x+1 ; y <= n; y ++)
				if(i&(1<<(y-1))) {
					if(dis[x][y]+k != abs(a[x]-a[y])) {
						fl = 0;
						break;
					}
				}
				if(!fl) break;
			}
			//if(fl) cout<<i<<"\n";
			cnt += fl;
		}
		cout<<cnt<<"\n";*/
	}
	return 0;
}
/*
100
3 0
1 2
2 3
1 2 3

3 1
1 2
2 3
-1 1 2

4 -2
1 2
2 3
2 4
0 1 0 0

10 -2
1 2
2 3
3 4
4 5
2 6
3 7
4 8
8 10
5 9
0 1 1 2 2 0 1 2 2 3

5 -2
2 1
3 2
4 1
5 4
1 2 -1 2 1
*/