#include<bits/stdc++.h>
using namespace std;

#define MAXN 2005
#define pb push_back
#define mo 1000000007
#define int long long
#define lowbit(x) ((x)&(-(x)))
#define ni(x) ksm(x,mo-2)

int dis[2005][2005];
vector<int>v[MAXN];
int a[MAXN],n,k;
int pw[MAXN];
int h[MAXN],s[MAXN],fa[MAXN];
int c[MAXN],nx[MAXN];
int dr[MAXN],st[MAXN],nn,W;

struct aa {
	int i,a;
}d[MAXN];
bool operator <(aa a,aa b) {
	return a.a < b.a || a.a == b.a && a.i < b.i;
}

int ksm(int x,int y) {
	int an = 1;
	for(; y > 0 ; y >>= 1,x = x*x%mo)
	if(y&1) an = an*x%mo;
	return an;
}

void add(int x,int y) {
	if(x <= 0) return;
//	cout<<"add "<<x<<" "<<y<<"\n";
	for(; x <= n; x += lowbit(x)) 
		c[x] = c[x]*y%mo;
//	cout<<"?\n";
}

int sum(int x) {
	//cout<<"sum "<<x<<"\n";
	int an = 1;
	for(; x > 0; x -= lowbit(x))
		an = an*c[x]%mo;
	//cout<<an<<"\n";
	return an;
}

void qlr(int l,int r,int x,int y) {
//	cout<<"* "<<l<<" "<<r<<" "<<x<<"/"<<y<<"\n";
	int w1 = x*nx[y]%mo;
	int w2 = y*nx[x]%mo;
//	cout<<w1<<","<<w2<<"\n";
	add(r+1,w2);
	add(l,w1); 
}

void dfs(int x,int ls,int s,int h) {
	dis[s][x] = h;
	for(auto y:v[x])
	if(y != ls) {
		dfs(y,x,s,h+1);
	}
}

int cnt2;
int dfn[MAXN],o[MAXN];
void dfs2(int x) {
//	cout<<x<<"?\n";
	cnt2 ++;
	dfn[x] = cnt2;
	h[x] = h[fa[x]] + 1;
	st[h[x]] = x;
	if(h[x] > W-1) {
		dr[x] = st[h[x]-(W-1)];
	} else dr[x] = 0;
	s[x] = 1;
	
	for(auto y:v[x])
	if(y != fa[x]) {
		fa[y] = x;
		dfs2(y);
		s[x] += s[y];
	}
}

bool ok(int i,int j) {
	return dis[i][j]+k == abs(a[i]-a[j]);
}

signed main() {
	int T;
	cin >> T;
	pw[0] = 1;
	for(int i = 1; i < MAXN; i ++) {
		pw[i] = (pw[i-1]<<1)%mo; 
		nx[i] = ni(i);
	}
	while(T --) {
		cin >> n >> k;
		for(int i = 1; i <= n; i ++) {
			v[i].clear();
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
		for(int i = 1; i <= n; i ++) {
			cin >> a[i];
			d[i] = {i,a[i]};
		}
		for(int i = 1; i <= n; i ++)
			dfs(i,0,i,0);
		W = -k/2;
		if(k > 0 || k%2 != 0 || W > n) {
			int ans = n;
			for(int i = 1; i <= n; i ++)
				for(int j = i+1; j <= n;j ++)
				if(ok(i,j))
					ans ++;
			cout<<ans%mo<<"\n";
			continue;
		}
		int ans = 0;
		sort(d+1,d+n+1);
		if(k == 0) {
			for(int i = 1; i <= n; i ++) {
				int x = d[i].i;
				fa[x] = 0;
				cnt2 = 0;
				dfs2(x);
				for(int j = 1; j <= n; j ++) {
					c[j] = 1;
					o[j] = 1;
				}
			//	cout<<x<<"----\n";
				for(int j = i+1; j <= n; j ++) {
					int y = d[j].i;
					if(ok(x,y)) {
						int at = sum(dfn[y]);
						ans = (ans+at)%mo; 
				//		cout<<x<<" "<<y<<" "<<at<<"\n";
						o[y] ++;
						qlr(dfn[y],dfn[y]+s[y]-1,o[y],o[y]-1);
					}				
				}
			}
			ans += n;
			cout<<ans%mo<<"\n";
			continue;
		}
		
		for(int i = 1; i <= n; i ++) {
			int x = d[i].i;
			fa[x] = 0;
			cnt2 = 0;
		//	cout<<"?!\n";
			dfs2(x);
			//cout<<x<<"-----\n";
			for(int j = 1; j <= n; j ++) {
				c[j] = 1;
				o[j] = 1;
			}
			
			for(int j = i+1; j <= n; j ++) {
				int y = d[j].i;
				//cout<<x<<","<<y<<"?\n";
				
				if(ok(x,y)) {
					int at = sum(dfn[y]);
				/*	cout<<x<<"->"<<y<<" "<<at<<" "<<dfn[y]<<"!\n";
					for(int i = 1; i <= n; i ++)
						cout<<c[i]<<" ";
					cout<<"\n";*/
					ans = (ans+at)%mo; 
				
					if(dr[y]) {
						int z = dr[y];
					//	cout<<x<<": +"<<" "<<y<<" "<<z<<"\n"; 
						o[z] ++;
					//	cout<<o[z]<<"\n";
						int fz = fa[z];
						qlr(dfn[fz],dfn[fz]+s[fz]-1,o[z],o[z]-1);
						qlr(dfn[z],dfn[z]+s[z]-1,o[z]-1,o[z]);
					}
				}
				
				
			}
		}
		ans += n;
		
		cout<<ans%mo<<"\n"; 
		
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
10
9 0
2 1
3 1
4 3
5 3
6 2
7 2
8 6
9 8
-4 -5 -3 2 5 -4 4 3 -2 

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