#include<bits/stdc++.h>
using namespace std;
const int MOD = 998244353,inv2 = (MOD + 1) / 2;
char bbbuf[1<<21],*p1,*p2;
#define gc() (p1 == p2 && (p2 = (p1 = bbbuf) + fread(bbbuf,1,1<<20,stdin),p1 == p2) ? 0 : *p1++)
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
bool St;
int n;
string s[150010];
const int MOD1 = 998244353,MOD2 = 1e9 + 7,base = 1e8 + 7;
int st[150010],tot = 0;
typedef pair<int,int> pii;
typedef long long ll;
ll FF(int x,int y){
	return 1LL * x * (MOD2 + 1) + y;
}
const int P = 1e7 + 19;
struct edge{
	ll to;
	int nxt;
}e[30000010];
int nE = 0,hd[P];
int buf[15000010],tmp[15000010],pre[15000010],L[150010],res[15000010],rev[15000010],pree[15000010],tmpp[15000010];
int getpos(ll x){
	ll v = x % P;
	int I = -1;
	for(int i = hd[v]; i; i = e[i].nxt){
		ll vv = e[i].to;
		if(vv == x){
			I = i;
			break;
		}
	}
	if(I == -1) e[++nE] = (edge){x,hd[v]},hd[v] = nE,I = nE;
	return I;
}
int lst = -1;
bool vis[150010];
int LIM,ALL = 0;
void dfs(int u){
//	cout<<"! "<<u<<'\n';
	vis[u] = 1;
	for(int j = 0; j < L[u] - LIM + 1; j++){
		int id = st[u] + j;
		int oo = res[id];
		while(tmp[oo]){
			int v = rev[tmp[oo]];
//			cout<<"? "<<u<<" "<<v<<'\n';
			if(!vis[v]) dfs(v);
			tmp[oo] = pre[tmp[oo]];
		}
	}
	lst = u;
}
void dfss(int u){
//	cout<<"!! "<<u<<'\n';
	vis[u] = 1;
	ALL++;
	for(int j = LIM - 1; j < L[u]; j++){
		int id = st[u] + j;
		int oo = buf[id];
		while(tmpp[oo]){
			int v = rev[tmpp[oo]];
//			cout<<"?? "<<u<<" "<<v<<'\n';
			if(!vis[v]) dfss(v);
			tmpp[oo] = pree[tmpp[oo]];
		}
	}
}
bool check(int lim){
	for(int i = 1; i <= tot; i++) tmp[buf[i]] = i,tmpp[res[i]] = i;
	LIM = lim;
	for(int i = 1; i <= n; i++) vis[i] = 0;
	lst = -1;
	dfs(1);
	for(int i = 1; i <= n; i++) vis[i] = 0;
	ALL = 0;
	dfss(lst);
	return ALL == n;
}
bool Ed;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	int mx = 0;
	for(int i = 1; i <= n; i++){
		cin>>s[i];
		int len = (int)s[i].size();
		L[i] = len;
		mx = max(mx,len);
		st[i] = tot + 1;
		int tmp1 = 0,tmp2 = 0;
		for(int j = 0; j < len; j++){
			int id = st[i] + j;
			tmp1 = (1LL * tmp1 * base + s[i][j]) % MOD1;
			tmp2 = (1LL * tmp2 * base + s[i][j]) % MOD2;
			buf[id] = getpos(FF(tmp1,tmp2));
			pre[id] = tmp[buf[id]],tmp[buf[id]] = id;
			rev[id] = i;
		}
		tmp1 = 0,tmp2 = 0;
		int oo1 = 1,oo2 = 1;
		for(int j = len - 1; j >= 0; j--){
			int id = st[i] + j;
			(tmp1 += 1LL * s[i][j] * oo1 % MOD1) %= MOD1;
			(tmp2 += 1LL * s[i][j] * oo2 % MOD2) %= MOD2;
			oo1 = 1LL * oo1 * base % MOD1;
			oo2 = 1LL * oo2 * base % MOD2;
			res[id] = getpos(FF(tmp1,tmp2));
			pree[id] = tmpp[res[id]],tmpp[res[id]] = id;
		}
		tot += len;
	}
	int l = 0,r = mx;
	while(l < r){
		int mid = (l + r + 1) >> 1;
		if(check(mid)) l = mid;
		else r = mid - 1;
	}
	cout<<l<<'\n';
    return 0;
}