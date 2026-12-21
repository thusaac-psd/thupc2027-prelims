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
const int n0 = 75, m0 = 55;
const int maxp = 70, maxq = 50;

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

vector <int> f[n0][m0];
vector < pair < int,vector<int> > > ans;
vector < pair < int,int > > used;
ll cnt[n0][m0];
ll a[n0];

struct opt{
	ll x,y;
};

signed main(){
	int T = rd();
	while(T--){
		int n = rd();
		ll sums = 0;
		rep(i,1,n){
			a[i] = rd();
			sums += a[i];
		}
		for (auto &pr : used){
			f[pr.first][pr.second].clear();
		}
		used.clear();
		memset(cnt,0,sizeof(cnt));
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
			if (d != 1 || p >= maxp || q >= maxq){
				pd = 1;
				break;
			}
			if (f[p][q].empty()){
				used.push_back({p,q});
			}
			cnt[p][q]++;
			f[p][q].push_back(i);
		}
		if (pd){
			puts("No");
			continue;
		}
		per(sum,maxp + maxq - 2,1){
			if (pd) break;
			vector < pair < int,int > > nodes;
			per(p,min(maxp - 1,sum),0){
				int q = sum - p;
				if (q < 0 || q >= maxq) continue;
				nodes.push_back({p,q});
			}
			int k = nodes.size();
			if (k == 0) continue;
			vector < vector < opt > > opts(k);
			bool layerOk = 1;
			rep(i,0,k - 1){
				int p = nodes[i].first;
				int q = nodes[i].second;
				ll c = cnt[p][q];
				if (c == 1){
					layerOk = 0;
					break;
				}
				if (c == 0){
					opts[i].push_back({0,0});
					continue;
				}
				int y_start = c & 1;
				for (int y = y_start; y <= c / 3; y += 2){
					ll rem = c - 3LL * y;
					if (rem < 0) break;
					if (rem % 2 != 0) continue;
					ll x = rem / 2;
					if (p == 0 && x > 0) continue;
					if (q == 0 && y > 0) continue;
					opts[i].push_back({x,(ll)y});
					if (opts[i].size() >= 3) break;
				}
				if (opts[i].empty()){
					layerOk = 0;
					break;
				}
			}
			if (!layerOk){
				pd = 1;
				break;
			}
			bool dp[55][3];
			int pre[55][3];
			memset(dp,0,sizeof(dp));
			memset(pre,-1,sizeof(pre));
			rep(j,0,(int)opts[0].size() - 1){
				int p = nodes[0].first;
				int q = nodes[0].second;
				bool valid = 1;
				int rp = p,rq = q - 1;
				if (rq >= 0 && rq < maxq && rp >= 0 && rp < maxp){
					ll sr = cnt[rp][rq] + opts[0][j].y;
					if (rp == 0 && rq == 0){
						if (sr != 1) valid = 0;
					}else{
						if (sr == 1) valid = 0;
					}
				}
				if (valid) dp[0][j] = 1;
			}
			rep(i,1,k - 1){
				int p_cur = nodes[i].first;
				int q_cur = nodes[i].second;
				rep(j,0,(int)opts[i].size() - 1){
					rep(prev_j,0,(int)opts[i - 1].size() - 1){
						if (!dp[i - 1][prev_j]) continue;
						int mp = p_cur;
						int mq = q_cur - 1;
						bool valid = 1;
						if (mp >= 0 && mp < maxp && mq >= 0 && mq < maxq){
							ll sm = cnt[mp][mq] + opts[i - 1][prev_j].x + opts[i][j].y;
							if (mp == 0 && mq == 0){
								if (sm != 1) valid = 0;
							}else{
								if (sm == 1) valid = 0;
							}
						}
						if (valid){
							dp[i][j] = 1;
							pre[i][j] = prev_j;
							break;
						}
					}
				}
			}
			int last = k - 1;
			int last_p = nodes[last].first;
			int last_q = nodes[last].second;
			int final_j = -1;
			rep(j,0,(int)opts[last].size() - 1){
				if (!dp[last][j]) continue;
				int lp = last_p - 1;
				int lq = last_q;
				bool valid = 1;
				if (lp >= 0 && lp < maxp && lq >= 0 && lq < maxq){
					ll sl = cnt[lp][lq] + opts[last][j].x;
					if (lp == 0 && lq == 0){
						if (sl != 1) valid = 0;
					}else{
						if (sl == 1) valid = 0;
					}
				}
				if (valid){
					final_j = j;
					break;
				}
			}
			if (final_j == -1){
				pd = 1;
				break;
			}
			vector <int> choice(k);
			int cur_j = final_j;
			per(i,k - 1,0){
				choice[i] = cur_j;
				if (i > 0) cur_j = pre[i][cur_j];
			}
			rep(i,0,k - 1){
				int p = nodes[i].first;
				int q = nodes[i].second;
				ll x = opts[i][choice[i]].x;
				ll y = opts[i][choice[i]].y;
				for (ll t = 0; t < x; ++t){
					int u = f[p][q].back();f[p][q].pop_back();
					int v = f[p][q].back();f[p][q].pop_back();
					int mn = min(u,v);
					ans.push_back({2,{u,v}});
					int np = p - 1,nq = q;
					if (f[np][nq].empty()){
						used.push_back({np,nq});
					}
					f[np][nq].push_back(mn);
					cnt[np][nq]++;
				}
				for (ll t = 0; t < y; ++t){
					int u = f[p][q].back();f[p][q].pop_back();
					int v = f[p][q].back();f[p][q].pop_back();
					int z = f[p][q].back();f[p][q].pop_back();
					int mn = min({u,v,z});
					ans.push_back({3,{u,v,z}});
					int np = p,nq = q - 1;
					if (f[np][nq].empty()){
						used.push_back({np,nq});
					}
					f[np][nq].push_back(mn);
					cnt[np][nq]++;
				}
			}
		}
		if (pd || f[0][0].size() != 1){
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
				wr(v);sp;
			}
			en;
		}
	}
	return 0;
}