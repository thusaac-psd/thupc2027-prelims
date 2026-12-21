#include <bits/stdc++.h>
#define il inline
#define ri register
#define sp putchar(' ')
#define en puts("")
#define gc getchar
#define rep(i,a,b) for (int i = (a); i <= (b); ++i)
#define per(i,a,b) for (int i = (b); i >= (a); --i)
using namespace std;

typedef long long ll;
const int N = 200006;
const int P = 75,Q = 55;

il ll rd(){
	ri char c;
	ri bool flag = 0;
	while((c = gc()) != EOF && (c < '0' || c > '9')){
		flag = (c == '-');
	}
	ri ll res = c - '0';
	while((c = gc()) != EOF && (c >= '0' && c <= '9')){
		res = (res << 3) + (res << 1) + c - '0';
	}
	return flag ? -res : res;
}

il void wr(ri ll x){
	if (x < 0){
		putchar('-');
		wr(-x);
	}else{
		if (x > 9) wr(x / 10);
		putchar(x % 10 + '0');
	}
}

vector <int> f[P][Q];
vector < pair < int,vector<int> > > ans;
int cnt[P][Q];
int cnt2[P][Q];
bool flag[P][Q];
ll a[N];

signed main(){
	int T = rd();
	while(T--){
		int n = rd();
		ll sums = 0;
		rep(i,1,n){
			a[i] = rd();
			sums += a[i];
		}
		rep(i,0,P - 1){
			rep(j,0,Q - 1){
				f[i][j].clear();
				cnt[i][j] = 0;
			}
		}
		memset(flag,0,sizeof(flag));
		memset(cnt2,0,sizeof(cnt2));
		ans.clear();
		bool pd = 0;
		rep(i,1,n){
			if (sums % a[i]){
				pd = 1;
				break;
			}
			ll d = sums / a[i];
			int p = 0,q = 0;
			while(!(d % 2)){
				d /= 2;
				++p;
			}
			while(!(d % 3)){
				d /= 3;
				++q;
			}
			if (d != 1 || p >= P || q >= Q){
				pd = 1;
				break;
			}
			cnt[p][q]++;
			f[p][q].push_back(i);
		}
		if (pd){
			puts("No");
			continue;
		}
		per(sum,P + Q - 2,2){
			if (pd) break;
			vector < pair < int,int > > nodes;
			per(p,min(P - 1,sum),0){
				int q = sum - p;
				if (q < 0 || q >= Q) continue;
				if (cnt[p][q] > 0) nodes.push_back({p,q});
			}
			int k = nodes.size();
			if (k == 0) continue;
			rep(i,0,P - 1){
				rep(j,0,Q - 1){
					flag[i][j] = 0;
				}
			}
			rep(i,0,k - 1){
				int p = nodes[i].first;
				int q = nodes[i].second;
				if (q > 0){
					flag[p][q - 1] = 1;
				}
				if (p > 0){
					flag[p - 1][q] = 1;
				}
			}
			rep(i,0,k - 1){
				int p = nodes[i].first;
				int q = nodes[i].second;
				if (q > 0){
					cnt2[p][q - 1] = cnt[p][q - 1];
				}
				if (p > 0){
					cnt2[p - 1][q] = cnt[p - 1][q];
				}
			}
			int sp1 = sum - 1;
			per(p,min(P - 1,sp1),0){
				int q = sp1 - p;
				if (q < 0 || q >= Q) continue;
				if (!flag[p][q] && cnt[p][q] == 1){
					pd = 1;
					break;
				}
			}
			if (pd) break;
			int prev_x = 0;
			rep(i,0,k - 1){
				int p = nodes[i].first;
				int q = nodes[i].second;
				int c = cnt[p][q];
				int y_start,y_end;
				bool single = 0;
				int y_only = 0;
				if (p == 0){
					if (c % 3 != 0){
						pd = 1;
						break;
					}
					y_only = c / 3;
					single = 1;
					y_start = y_end = y_only;
				}else if (q == 0){
					if (c % 2 != 0){
						pd = 1;
						break;
					}
					y_start = y_end = 0;
					single = 1;
				}else{
					y_start = c & 1;
					y_end = c / 3;
					if ((y_end & 1) != (c & 1)) --y_end;
					if (y_start > y_end){
						pd = 1;
						break;
					}
				}
				int forbid1 = -1, forbid2 = -1;
				if (i == 0){
					if (q > 0){
						forbid1 = 1 - cnt2[p][q - 1];
					}
				}else{
					int pp = nodes[i - 1].first;
					int qq = nodes[i - 1].second;
					if (pp > 0){
						forbid1 = 1 - cnt2[pp - 1][qq] - prev_x;
					}
				}
				if (i == k - 1){
					if (p > 0){
						int val = c - 2 * (1 - cnt2[p - 1][q]);
						if (val % 3 == 0){
							int fy = val / 3;
							if (fy >= y_start && fy <= y_end && ((fy - y_start) % 2 == 0)){
								if (forbid1 == -1) forbid1 = fy;
								else forbid2 = fy;
							}
						}
					}
				}
				int y = -1;
				if (single){
					if (y_only != forbid1 && y_only != forbid2){
						y = y_only;
					}
				}else{
					int t = y_start;
					while (t <= y_end){
						if (t != forbid1 && t != forbid2){
							y = t;
							break;
						}
						t += 2;
					}
				}
				if (y == -1){
					pd = 1;
					break;
				}
				int x = (c - 3 * y) / 2;
				prev_x = x;
				int t2 = 0;
				while (t2 < x){
					int u = f[p][q].back(); f[p][q].pop_back();
					int v = f[p][q].back(); f[p][q].pop_back();
					int mn = min(u,v);
					ans.push_back({2,{u,v}});
					int np = p - 1, nq = q;
					f[np][nq].push_back(mn);
					cnt[np][nq]++;
					++t2;
				}
				int t3 = 0;
				while (t3 < y){
					int u = f[p][q].back(); f[p][q].pop_back();
					int v = f[p][q].back(); f[p][q].pop_back();
					int z = f[p][q].back(); f[p][q].pop_back();
					int mn = min({u,v,z});
					ans.push_back({3,{u,v,z}});
					int np = p, nq = q - 1;
					f[np][nq].push_back(mn);
					cnt[np][nq]++;
					++t3;
				}
				cnt[p][q] = 0;
			}
		}
		if (pd){
			puts("No");
			continue;
		}
		int c10 = cnt[1][0];
		if (c10 > 0){
			if (c10 % 2 != 0){
				pd = 1;
			}else{
				int x = c10 / 2;
				int t = 0;
				while (t < x){
					int u = f[1][0].back(); f[1][0].pop_back();
					int v = f[1][0].back(); f[1][0].pop_back();
					int mn = min(u,v);
					ans.push_back({2,{u,v}});
					f[0][0].push_back(mn);
					cnt[0][0]++;
					++t;
				}
				cnt[1][0] = 0;
			}
		}
		if (pd){
			puts("No");
			continue;
		}
		int c01 = cnt[0][1];
		if (c01 > 0){
			if (c01 % 3 != 0){
				pd = 1;
			}else{
				int y = c01 / 3;
				int t = 0;
				while (t < y){
					int u = f[0][1].back(); f[0][1].pop_back();
					int v = f[0][1].back(); f[0][1].pop_back();
					int z = f[0][1].back(); f[0][1].pop_back();
					int mn = min({u,v,z});
					ans.push_back({3,{u,v,z}});
					f[0][0].push_back(mn);
					cnt[0][0]++;
					++t;
				}
				cnt[0][1] = 0;
			}
		}
		if (pd || cnt[0][0] != 1){
			puts("No");
			continue;
		}
		puts("Yes");
		wr(ans.size());
		en;
        for (auto s : ans){
			wr(s.first);
			sp;
			for (auto v : s.second){
				wr(v);
				sp;
			}
			en;
		}
	}
	return 0;
}