
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N=2000005;

int n,a[N],head[N],nxt[N*2],to[N*2],fa[N],q[N],cnt;
ll f[N][3],x[N];

void add(int u,int v){
	to[++cnt] = v;
	nxt[cnt] = head[u];
	head[u] = cnt;
}

void ins(int u,ll val){
	ll *best=f[u];
	if(val > best[0]) best[2] = best[1],best[1] = best[0],best[0] = val;
	else if(val > best[1]) best[2] = best[1],best[1] = val;
	else if(val > best[2]) best[2] = val;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--){
		cin>>n;
		cnt=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			head[i]=0;
			f[i][0] = f[i][1] = f[i][2] = max(a[i],0);
		}
		for(int i=1,u,v;i<n;i++){
			cin >> u >> v;
			add(u,v);
			add(v,u);
		}
		int tail = 1;
		q[0] = 1;
		fa[1] = 0;
		for(int front=0;front<tail;front++){
			int u=q[front];
			for(int i=head[u];i;i=nxt[i]){
				int v=to[i];
				if(v!=fa[u]){
					fa[v]=u;
					q[tail++]=v;
				}
			}
		}
		for(int i=n-1;i>=1;i--){
			int u = q[i],p = fa[u];
			ll diff = 1ll*a[u]-a[p];
			ins(p,f[u][1]-max(diff,0ll));
			ins(p,f[u][0]-min(diff,0ll));
		}
		ll ans = 0;
		a[0] = 0,x[0] = 0;
		for(int i = 0;i < n;i++){
			int u = q[i],p = fa[u];
			ll diff = (ll)a[u]-a[p];
			ll pre = x[p];
			x[u] = min({f[u][0],max(f[u][1],pre+min(diff,0LL)),max(f[u][2],pre+max(diff,0LL))});
			ans += max(x[u]-pre,0LL)+max(x[u]-pre-diff,0LL);
		}
		cout << ans << "\n";
	}
	return 0;
}