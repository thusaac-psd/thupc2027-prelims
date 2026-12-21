#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 998244353,inv2 = (MOD + 1) / 2;
char buf[1<<21],*p1,*p2;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf,1,1<<20,stdin),p1 == p2) ? 0 : *p1++)
template <typename T>
inline void read(T& x){
    x = 0;
    int f = 1;
    char ch = gc();
    while(!isdigit(ch)){
        if(ch == '-') f = -1;
        ch = gc();
    }
    while(isdigit(ch)){
        x = (x << 1) + (x << 3) + ch - '0';
        ch = gc();
    }
    x *= f;
}
template <typename T>
inline void write(T x){
    if(x < 0) putchar('-'),x = -x;
    if(x > 9) write(x / 10);
    putchar(x % 10 + '0');
}
int qpow(int a,int b,int P = MOD){
    int res = 1;
    for( ; b; b >>= 1){
        if(b & 1) res = (res * a) % P;
        a = (a * a) % P;
    }
    return res;
}
const int INF = 1e18 + 7;
int T,n;
int a[2000010],f[2000010][8];
struct edge{
	int to,nxt;
}e[4000010];
int nE = 1,hd[2000010];
void add(int u,int v){
	e[++nE] = (edge){v,hd[u]};
	hd[u] = nE;
}
int g[8],h[8][8],cop[8];
void dfs(int u,int fa){
	for(int i = 0; i < 8; i++) f[u][i] = -INF;
	for(int i = hd[u]; i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa) continue;
		dfs(v,u);
	}
	for(int o = -1; o <= 1; o++){
		for(int i = 0; i < 8; i++) g[i] = -INF;
		g[(1LL << (o + 1))] = o * a[u];
		for(int i = hd[u]; i; i = e[i].nxt){
			int v = e[i].to;
			if(v == fa) continue;
			for(int j = 0; j < 8; j++) cop[j] = g[j],g[j] = -INF;
			for(int j = 0; j < 8; j++){
				for(int s = 0; s < 8; s++){
					if(h[j][s] == -1) continue;
					g[h[j][s]] = max(g[h[j][s]],cop[j] + f[v][s]);
				}
			}
		}
		for(int i = 0; i < 8; i++) f[u][i] = max(f[u][i],g[i]);
	}
}
signed main(){
	for(int s = 0; s < 8; s++){
		for(int t = 0; t < 8; t++){
			bool flag = 1;
			int ALL = s;
			for(int i = 0; i < 3; i++){
				if(s >> i & 1LL ^ 1LL) continue;
				for(int j = 0; j < 3; j++){
					if(t >> j & 1LL ^ 1LL) continue;
					int A = i - 1,B = j - 1;
					if(A + B < -1 || A + B > 1){
						flag = 0;
						break;
					}
					ALL |= (1LL << (A + B + 1));
				}
				if(!flag) break;
			}
			if(!flag) h[s][t] = -1;
			else h[s][t] = ALL;
		}
	}
	read(T);
	while(T--){
		nE = 1;
		read(n);
		for(int i = 1; i <= n; i++) hd[i] = 0;
		for(int i = 1; i <= n; i++) read(a[i]);
		for(int i = 1,u,v; i < n; i++) read(u),read(v),add(u,v),add(v,u);
		dfs(1,0);
		int ans = -INF;
		for(int i = 0; i < 8; i++) ans = max(ans,f[1][i]);
		printf("%lld\n",ans);
	}
    return 0;
}