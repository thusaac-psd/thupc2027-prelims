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
const int N = 75,M = 55;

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

vector <int> f[N][M];
vector < pair < int,vector<int> > > ans;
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
		rep(i,0,70){
			rep(j,0,50){
				f[i][j].clear();
			}
		}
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
			if (d != 1){
				pd = 1;
				break;
			}
			f[p][q].push_back(i);
		}
		if (pd){
			puts("No");
			continue;
		}
		per(now,120,0){
			if (pd == 1) break;
			per(p,min(70,now),0){
				int q = now - p;
				if (q < 0 || q > 50) continue;
				if (p == q && p == 0) continue;
				if (f[p][q].empty()) continue;
				int a,b,c = f[p][q].size();
				if (c == 1){
					pd = 1;
					break;
				}
				if (c == 2){
					if (p == 0){ pd = 1; break; }
					a = 1,b = 0;
				}else if (c == 3){
					if (q == 0){ pd = 1; break; }
					a = 0,b = 1;
				}else if (c == 4){
					if (p == 0){ pd = 1; break; }
					a = 2,b = 0;
				}else if (c == 5){
					if (p == 0 || q == 0){ pd = 1; break; }
					a = 1,b = 1;
				}else if (c == 6){
					if (p == 0){
						if (q == 0){ pd = 1; break; }
						a = 0,b = 2;
					}else{
						a = 3,b = 0;
					}
				}else if (c == 7){
					if (p == 0 || q == 0){ pd = 1; break; }
					a = 2,b = 1;
				}else if (c == 8){
					if (p == 0){ pd = 1; break; }
					a = 4,b = 0;
				}else if (c == 9){
					if (q == 0){ pd = 1; break; }
					a = 0,b = 3;
				}else if (c == 10){
					if (p == 0 || q == 0){ pd = 1; break; }
					a = b = 2;
				}else if (c == 11){
					int s1 = f[p - 1][q].size(),s2 = f[p][q - 1].size();
					if (s1 != 0){
						a = 1,b = 3;
					}else if (s2 != 0){
						a = 4,b = 1; 
					}else{
						pd = 1;
						break; 
					}
				}else{
					if (c % 2 == 0){
						b = 2;
						a = (c - 6) / 2;
					}else{
						b = 3;
						a = (c - 9) / 2;
					}
				}
				rep(k,1,a){
					int u = f[p][q].back();f[p][q].pop_back();
					int v = f[p][q].back();f[p][q].pop_back();
					int mn = min(u,v);
					ans.push_back({2,{u,v}});
					f[p - 1][q].push_back(mn);
				}
				rep(k,1,b){
					int u = f[p][q].back();f[p][q].pop_back();
					int v = f[p][q].back();f[p][q].pop_back();
					int z = f[p][q].back();f[p][q].pop_back();
					int mn = min({u,v,z});
					ans.push_back({3,{u,v,z}});
					f[p][q - 1].push_back(mn);
				}
				if (!f[p][q].empty()){
					pd = 1;
					break;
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