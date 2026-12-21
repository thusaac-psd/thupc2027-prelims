#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N = 2e3 + 9;
const ll mod = 1e9 + 7;
const int inf = 0x3f3f3f3f;
const ll NEG = -(1ll << 60);
vector<int>t[N];
int d[N][N],a[N];
int zdjd[N];
int n,k;
void bfs(int s){
	for(int i = 1;i <= n;i++){
		zdjd[i] = inf;
	}
	zdjd[s] = 0;
	queue<int>q;
	q.push(s);
	while(!q.empty()){
		int u = q.front();
		q.pop();
		for(auto v : t[u]){
			if(zdjd[v] != inf) continue;
			zdjd[v] = zdjd[u] + 1;
			q.push(v);
		}
	}
	return;
}

ll pow2[N];

void solve(){
	scanf("%d%d",&n,&k);
	for(int i = 1;i <= n;i++){
		t[i].clear();
	}
	for(int i = 1;i < n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		t[u].push_back(v);
		t[v].push_back(u);
	}
	
	for(int i = 1;i <= n;i++){
		scanf("%d",&a[i]);
	}
	
	for(int i = 1;i <= n;i++){
		bfs(i);
		for(int j = 1;j <= n;j++){
			d[i][j] = zdjd[j];
		}
	}
	
	ll ans = n;
	for(int i = 1;i <= n;i++){
		for(int j = 1;j <= n;j++){
			if(i == j) continue;
			if(abs(a[i] - a[j]) == d[i][j] + k) ans++;
			if(ans == mod) ans = 0;
		}
	}
	
	if(k <= 0 && k % 2 == 0){
		if(k == 0){
			for(int u = 1;u <= n;u++){
				int m = 0;
				for(auto v : t[u]){
					for(int x = 1;x <= n;x++){
						if(d[u][x] > d[v][x] && a[x] == a[u] + d[u][x]) m++;	
					}
				}
				ans = (ans + pow2[m] - 1ll) % mod; 
			}
		}
		else{
			int d1 = -k / 2;
			if(d1 <= n){
				for(int i = 1;i <= n;i++){
					vector<map<ll,int>>p;
					for(auto v : t[i]){
						for(int x = 1;x <= n;x++){
							if(d[v][x] < d[i][x] && d[i][x] == d1) p[a[x]]++;
						}						
					}
					if(!mp.empty()) p.push_back(mp); 
				}
				
				map<ll,bool>allv;
				for(auto &mp : p){
					for(auto &it : mp) allv[it.first] = true;
				}
				
				for(auto &mp : allv){
					ll V = mp.first;
					vector<ll>dp(p.size() + 1,0);
					dp[0] = 1;
					int sz1 = 0;
					for(auto &it : p){
						if(it.count(V)){
							ll w = it[V];
							for(int i = sz1;i >= 0;i--){
								dp[i+1] = (dp[i+1] + dp[i] * w % mod) % mod;
							}
							sz1++;
						}
					}
					for(int i = 3;i <= sz1;i++){
						ans = (ans + dp[i]) % mod;
					}
				}
			}
		}
	}
	
	printf("%lld\n",ans);
	
	return;
}

int main(){
	int T;
	scanf("%d",&T);
	pow2[0] = 1;
	for(int i = 1;i <= N - 5;i++){
		pow2[i] = pow2[i-1] * 2ll % mod;
	}
	
	while(T--){
		solve();
	}
	return 0;
}

