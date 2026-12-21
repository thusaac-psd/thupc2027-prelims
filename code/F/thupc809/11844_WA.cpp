#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m, tot, flag, mxx, mxy, cnt, a[200010], rev[105][105];
struct node{
	int x, y, id;
}b[200010];
struct Cmp{
	int x, y;
	bool operator < (const Cmp &A) const{
		return x + y < A.x + A.y;
	}
}c[5010];
vector <int> d[5010];
vector <int> ans[1000010];
signed main(){
	scanf ("%lld", &t);
	while (t --){
		for (int i=1; i<=cnt; i++) ans[i].clear();
		tot = m = cnt = 0;
		scanf ("%lld", &n);
		for (int i=1; i<=n; i++){
			scanf ("%lld", &a[i]);
			tot += a[i];
		}
		flag = mxx = mxy = 0;
		for (int i=1; i<=n; i++){
			if (tot % a[i]) flag = 1;
			a[i] = tot / a[i];
			b[i].x = b[i].y = 0, b[i].id = 1;
			while (a[i] % 2 == 0) b[i].x ++, a[i] /= 2;
			while (a[i] % 3 == 0) b[i].y ++, a[i] /= 3;
		//	printf ("%d : %d %d\n", i, b[i].x, b[i].y);
			if (a[i] > 1) flag = 1;
			mxx = max(mxx, b[i].x);
			mxy = max(mxy, b[i].y);
		}
		if (flag){
			puts ("No");
			continue;
		}
		for (int i=0; i<=mxx; i++){
			for (int j=0; j<=mxy; j++){
				c[++m].x = i, c[m].y = j;
			}
		}
		sort (c+1, c+m+1);
		for (int i=1; i<=m; i++){
			rev[c[i].x][c[i].y] = i;
			d[i].clear();
		}
		for (int i=1; i<=n; i++){
			d[rev[b[i].x][b[i].y]].push_back(i);
		}
		for (int i=m; i>=2; i--){
			sort (d[i].begin(), d[i].end());
			int sz = d[i].size(), idx = c[i].x, idy = c[i].y;
			if (!sz) continue;
		//	printf ("now : %lld %lld\n", idx, idy);
		//	for (int j=0; j<sz; j++){
		//		printf ("%lld ", d[i][j]);
		//	}
		//	puts ("");
			if (sz == 1){
				flag = 1;
				break;
			}
			if (!idx){
				if (sz % 3){
					flag = 1;
					break;
				}
				for (int j=0; j<sz/3; j++){
					cnt ++;
					ans[cnt].push_back(3); ans[cnt].push_back(d[i][j*3]); ans[cnt].push_back(d[i][j*3+1]); ans[cnt].push_back(d[i][j*3+2]);
					d[rev[idx][idy-1]].push_back(d[i][j*3]);
				}
				continue;
			}
			if (!idy){
				if (sz % 2){
					flag = 1;
					break;
				}
				for (int j=0; j<sz/2; j++){
					cnt ++;
					ans[cnt].push_back(2); ans[cnt].push_back(d[i][j*2]); ans[cnt].push_back(d[i][j*2+1]);
					d[rev[idx-1][idy]].push_back(d[i][j*2]);
				}
				continue;
			}
			if (sz == 2){
				cnt ++;
				ans[cnt].push_back(2); ans[cnt].push_back(d[i][0]); ans[cnt].push_back(d[i][1]);
				d[rev[idx-1][idy]].push_back(d[i][0]);
			}
			else if (sz == 3){
				cnt ++;
				ans[cnt].push_back(3); ans[cnt].push_back(d[i][0]); ans[cnt].push_back(d[i][1]); ans[cnt].push_back(d[i][2]);
				d[rev[idx][idy-1]].push_back(d[i][0]);
			}
			else{
				int n3 = sz / 3, n2 = 0;
				if (sz % 3 == 2) n2 = 1;
				else if (sz % 3 == 1) n3 --, n2 = 2;
				for (int j=0; j<n3; j++){
					cnt ++;
					ans[cnt].push_back(3); ans[cnt].push_back(d[i][j*3]); ans[cnt].push_back(d[i][j*3+1]); ans[cnt].push_back(d[i][j*3+2]);
					d[rev[idx][idy-1]].push_back(d[i][j*3]);
				} 
				if (n2 == 1){
					cnt ++;
					ans[cnt].push_back(2); ans[cnt].push_back(d[i][sz-2]); ans[cnt].push_back(d[i][sz-1]);
					d[rev[idx-1][idy]].push_back(d[i][sz-2]);
				}
				else if (n2 == 2){
					
					cnt ++;
					ans[cnt].push_back(2); ans[cnt].push_back(d[i][sz-2]); ans[cnt].push_back(d[i][sz-1]);
					d[rev[idx-1][idy]].push_back(d[i][sz-2]);
					
					cnt ++;
					ans[cnt].push_back(2); ans[cnt].push_back(d[i][sz-4]); ans[cnt].push_back(d[i][sz-3]);
					d[rev[idx-1][idy]].push_back(d[i][sz-4]);
				}
			}
		}
		if (flag){
			puts ("No");
			continue;
		}
		if (d[1].size() == 1){
			puts ("Yes");
			printf ("%lld\n", cnt);
			for (int i=1; i<=cnt; i++){
				for (int j=0; j<ans[i].size(); j++){
					printf ("%lld ", ans[i][j]);
				}
				puts ("");
			}
		}
		else puts ("No");
	}
	return 0;
}
