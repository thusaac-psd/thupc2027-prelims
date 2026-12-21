#include <bits/stdc++.h>
#define ll long long
#define int long long
#define PII pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read(){
	int f=1,s=0;
	char p=getchar();
	while(p<'0'||'9'<p){
		if(p=='-') f=-1;
		p=getchar();
	}
	while('0'<=p&&p<='9'){
		s=s*10+(p-'0');
		p=getchar();
	}
	return s*f;
}
inline int ksm(int a,int b,int p){
	int s=1;
	for(;b;b>>=1,a=a*a%p){
		if(b&1){
			s=s*a%p;
		}
	}
	return s;
}
const int N=5e6+5;
int to[N],nxt[N],frt[N],idx,op[N]; 
inline void add_edge(int x,int y){
	to[++idx]=y;
	nxt[idx]=frt[x];
	frt[x]=idx;
} 
int ff,fl,deg[N];
void update(int x){
	if(op[x]==1){
		ff=1;
		return ;
	}
	if(op[x]!=0||deg[x]>1) return ;
	fl++;
	for(int i=frt[x];i;i=nxt[i]){
		deg[to[i]]--;
	}
	op[x]=-1;
	for(int i=frt[x];i;i=nxt[i]){
		int j=to[i];
		update(j);
	}
}
int now,n;
PII a[N];
inline void modify(int x){
	op[x]=0;
	int fl1=0,fl2=0;
	for(int i=frt[x];i;i=nxt[i]){
		if(op[to[i]]==1) ++fl1;
		if(op[to[i]]==0) ++fl2;
	}
	if(fl1&&fl2){
		return ;
	}
	if(fl1+fl2==1){
		ff=0;
		fl=-1;
		update(x);
		now-=(ff&fl);
		return ;
	} 
	if(!fl1){
		now-=(fl2-1);
	}
	if(!fl2){
		++now;
	}
}
int ans;
int tmp[N];
inline void solve(){
	cin>>n;
	ans=0;
	for(int i=1;i<=n;++i) frt[i]=deg[i]=0; 
	for(int i=1;i<=n;++i){
		cin>>a[i].fi;
		a[i].se=i; 
	} 
	sort(a+1,a+1+n);
	for(int i=1;i<n;++i){
		int x,y;
		cin>>x>>y;
		deg[x]++;
		deg[y]++;
		add_edge(x,y);
		add_edge(y,x); 
	}
	for(int i=1;i<=n;++i){
		tmp[i]=deg[i];
	}
	for(int i=1;i<=n;++i){
		op[i]=1;
	}
	now=1;
	a[n+1].fi=a[n].fi;
	a[n+1].se=0;
	a[0].se=0;
	a[0].fi=0;
	for(int i=0;i<=n;++i){
//		cout<<a[i].se<<"ai.se"<<'\n'; 
		if(a[i].se) modify(a[i].se);
//		for(int j=1;j<=n;++j) cout<<op[j]<<' ';
//		cout<<'\n';
//		cout<<now<<'\n';
		if(a[i+1].fi>0){
//			cout<<a[i].se<<' '<<now<<"QWQ"<<'\n'; 
			ans+=now*(a[i+1].fi-max(a[i].fi,0ll));
		}
	} 
	for(int i=1;i<=n;++i){
		op[i]=1;
		deg[i]=tmp[i];
	}
	now=1;
	a[n+1].fi=0;
	for(int i=n+1;i>=1;--i){
		if(a[i].se) modify(a[i].se);
		if(a[i-1].fi<0){
//			cout<<now<<'\n'; 
			ans+=now*(min(0ll,a[i].fi)-a[i-1].fi);
		}
	}
	cout<<ans<<'\n';
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0); 
	int t=1;
	cin>>t;
	while(t--){
		solve();
	}
	return 0;
}




