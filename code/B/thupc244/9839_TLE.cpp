#pragma GCC optimize("O2,O3")
#pragma GCC target("avx2,sse3")
#include<bits/stdc++.h>
using namespace std;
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
const int P = 55000013;
int nE;
int key[P+3000];ll val[P+3000];
int buf[15000010],tmp[30000010],pre[15000010],L[150010],res[15000010],rev[15000010];
int getpos(ll x){
    int p=x%P;
    while(val[p]&&val[p]!=x)p++;
    if(!val[p])val[p]=x,key[p]=++nE;
    return key[p];
}
int lst = -1;
bool vis[150010];
int ALL = 0;
int tmpl[150010];
bool Ed;
const int INF = 1e9 + 7;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int mn = INF;
    tmp[0] = pre[0] = 1;
    for(int i = 1; i <= 15000000; i++) tmp[i] = 1LL * tmp[i - 1] * base % MOD1,pre[i] = 1LL * pre[i - 1] * base % MOD2;
    for(int i = 1; i <= n; i++){
        cin>>s[i];
        int len = (int)s[i].size();
        L[i] = len;
        mn = min(mn,len);
        st[i] = tot + 1;
        ll tmp1 = 0,tmp2 = 0;
        for(int j = 0; j < len; j++){
            int id = st[i] + j;
            tmp1 = (tmp1 * base + s[i][j]) % MOD1;
            tmp2 = (tmp2 * base + s[i][j]) % MOD2;
            buf[id] = getpos(FF(tmp1,tmp2));
            rev[id] = i;
        }
        tmp1 = 0,tmp2 = 0;
        for(int j = len - 1; j >= 0; j--){
            int id = st[i] + j;
            (tmp1 += 1LL * s[i][j] * tmp[len - 1 - j]) %= MOD1;
            (tmp2 += 1LL * s[i][j] * pre[len - 1 - j]) %= MOD2;
            res[id] = getpos(FF(tmp1,tmp2));
        }
        tot += len;
    }
//    cerr<<1.0 * clock() / CLOCKS_PER_SEC<<'\n';
    int ans = INF;
    int tmpv = mn;
    memset(vis,0,sizeof(vis));
    vis[1] = 1;
    memset(tmp,0,sizeof(tmp));
    for(int i = 1; i <= tot; i++) pre[i] = tmp[buf[i]],tmp[buf[i]] = i;
    for(int i = 1; i <= n; i++) tmpl[i] = L[i] + 1;
    while(tmpv > 0){
    	queue<int>q;
    	for(int i = 1; i <= n; i++) if(vis[i]) q.push(i);
    	ALL = 0;
    	while(!q.empty()){
    		int u = q.front();
    		q.pop();
    		ALL++;
    		while(tmpl[u] > tmpv){
    			tmpl[u]--;
    			int id = st[u] + (L[u] - tmpl[u]);
    			int oo = res[id];
		        while(tmp[oo]){
		            int v = rev[tmp[oo]];
		            if(!vis[v]) q.push(v),vis[v] = 1;
		            tmp[oo] = pre[tmp[oo]];
		        }
			}
		}
		if(ALL == n) break;
		tmpv--;
	}
	ans = min(ans,tmpv);
	tmpv = mn;
    memset(vis,0,sizeof(vis));
    vis[1] = 1;
    memset(tmp,0,sizeof(tmp));
    for(int i = 1; i <= tot; i++) pre[i] = tmp[res[i]],tmp[res[i]] = i;
    for(int i = 1; i <= n; i++) tmpl[i] = L[i] + 1;
    while(tmpv > 0){
    	queue<int>q;
    	for(int i = 1; i <= n; i++) if(vis[i]) q.push(i);
    	ALL = 0;
    	while(!q.empty()){
    		int u = q.front();
    		q.pop();
    		ALL++;
    		while(tmpl[u] > tmpv){
    			tmpl[u]--;
    			int id = st[u] + tmpl[u] - 1;
    			int oo = buf[id];
		        while(tmp[oo]){
		            int v = rev[tmp[oo]];
		            if(!vis[v]) q.push(v),vis[v] = 1;
		            tmp[oo] = pre[tmp[oo]];
		        }
			}
		}
		if(ALL == n) break;
		tmpv--;
	}
	ans = min(ans,tmpv);
    cout<<ans<<'\n';
//    cerr<<1.0 * clock() / CLOCKS_PER_SEC<<'\n';
//    cerr<<1.0 * (&St - &Ed) / 1048576.0<<'\n';
    return 0;
}