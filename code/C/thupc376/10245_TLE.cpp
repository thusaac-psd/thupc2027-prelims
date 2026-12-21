#include<bits/stdc++.h>
#define lowbit(x) x & (-x)
#define pi pair<ll, ll>
#define ls(k) k << 1
#define rs(k) k << 1 | 1
#define fi first
#define se second
using namespace std;
typedef __int128 __;
typedef long double lb;
typedef double db;
typedef unsigned long long ull;
typedef long long ll;
const int N = 1e5 + 10;
const ll inf = 2e18;
inline ll read(){
    ll x = 0, f = 1;
    char c = getchar();
    while(c < '0' || c > '9'){
        if(c == '-')
          f = -1;
        c = getchar();
    }
    while(c >= '0' && c <= '9'){
        x = (x << 1) + (x << 3) + (c ^ 48);
        c = getchar();
    }
    return x * f;
}
inline void write(ll x){
	if(x < 0){
		putchar('-');
		x = -x;
	}
	if(x > 9)
	  write(x / 10);
	putchar(x % 10 + '0');
}
struct Node{
	ll c, t;
	inline bool operator<(const Node&rhs){
		if(t ^ rhs.t)
		  return t < rhs.t;
		return c > rhs.c;
	}
}A[N];
int n, q;
ll c[N], t[N], s[N], d[N];
inline void solve(){
	ll ans = -1;
	for(int i = 1; i <= n; ++i){
		A[i] = {c[i], t[i]};
		if(A[i].t == -1)
		  A[i].t = inf;
	}
	sort(A + 1, A + n + 1);
	for(int i = 1; i <= n; ++i){
		d[i] = max(0ll, n - A[i].c);
		s[i] = -i;
	}
	A[n + 1].t = -1;
	for(int i = n; i >= 0; --i){
		for(int j = d[i]; j <= n; ++j){
			if(s[j] + 1 > 0){
				ans = A[i].t;
				break;
			}
			++s[j];
		}
		if(ans != -1)
		  break;
	}
	write(ans == inf ? -1 : ans);
	putchar('\n');
}
int main(){
	n = read(), q = read();
	for(int i = 1; i <= n; ++i)
	  c[i] = read(), t[i] = read();
	solve();
	while(q--){
		int x = read();
		c[x] = read(), t[x] = read();
		solve();
	}
	return 0;
}
/*
4 4
3 10
1 -1
1 -1
2 -1
1 3 -1
2 0 7
1 100 15
1 4 10

4 0
100 15
0 7
1 -1
2 -1
*/