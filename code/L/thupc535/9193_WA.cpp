#include<bits/stdc++.h>
#define N 2005
#define ll long long
#define mod 1000000007
using namespace std;
template<typename T> void read(T &x){
	x=0;int f=0;char c=getchar();
	for(;c<'0'||c>'9';c=getchar()) f=(c=='-');
	for(;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
	if(f) x=-x;
}
int T,n,k,L;
ll pw[N],ans;
vector<int> ver[N];
int a[N];
int d[N],dt,a2[N];
int dis[N][N];
int a3[N][N];
void dfs1(int rt,int x,int fa){
	if(x!=rt) dis[rt][x]=dis[rt][fa]+1;
	for(int y:ver[x]) if(y!=fa) dfs1(rt,y,x);
}
int c[N];

int st[N],top,dep[N];
vector<int> son1[N],son2[N];
void dfs2(int x,int fa){
	st[++top]=x;
	if(fa) dep[x]=dep[fa]+1;
	else dep[x]=0;
	if(top-L>0) son1[st[top-L]].push_back(x);
	if(L>0&&top-L>0) son2[st[top-L+1]].push_back(x);	
	for(int y:ver[x]) if(y!=fa) dfs2(y,x);
	top--;
}
int c1[N],c2[N],c3[N];

void dfs3(int x,int fa){
	for(int z:son1[x]) c3[a3[z][dep[x]]]++;
	for(int z:son1[x]) {
		int num=a3[z][dep[x]];
		if(!num) continue;
		ans=(ans+(pw[c1[num]]-1)*pw[c2[num]]%mod*(pw[c3[num]]-1))%mod;
		c3[num]=0;
	}
	for(int z:son1[x]) c2[a3[z][dep[x]]]++;
	for(int y:ver[x]){
		if(y==fa) continue;
		for(int z:son2[y]) c2[a3[z][dep[x]]]--;
		dfs3(y,x);
		for(int z:son2[y]) c2[a3[z][dep[x]]]++;
	}
	for(int z:son1[x]) c2[a3[z][dep[x]]]--;
}


void solve(){
	dt=0;
	for(int i=1;i<=n;i++) d[++dt]=a[i];
	sort(d+1,d+dt+1);
	dt=unique(d+1,d+dt+1)-d-1;
	memset(a3,0,sizeof(a3));
	for(int i=1;i<=n;i++) {
		a2[i]=lower_bound(d+1,d+dt+1,a[i])-d;
		a3[i][0]=a2[i];
		for(int j=1;j<a2[i];j++) if(a[i]-d[j]<=n) a3[i][a[i]-d[j]]=j;
	}
	pw[0]=1;
	for(int i=1;i<=n;i++) pw[i]=pw[i-1]*2%mod;
	
	ans=n;
	for(int i=1;i<=n;i++) dfs1(i,i,0);
	if(k>0||k%2){
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(abs(a[i]-a[j])==dis[i][j]+k) ans++;
			}
		}
		return;
	}
	L=-k/2;
	for(int i=1;i<=n;i++){
		memset(c,0,sizeof(c));
		for(int j=1;j<=n;j++) 
			if(dis[i][j]==L){
				ans=(ans+pw[c[a2[j]]]-1)%mod;
				c[a2[j]]++;
			}
	}
	//cerr<<ans<<"\n";
	for(int i=1;i<=n;i++){
		dfs2(i,0);
		memset(c1,0,sizeof(c1));
		memset(c2,0,sizeof(c2));
		memset(c3,0,sizeof(c3));
		for(int z:son1[i]) c1[a2[z]]++;
		for(int y:ver[i]){
			for(int z:son2[y]) c1[a2[z]]--;
			dfs3(y,i);
			for(int z:son2[y]) c1[a2[z]]++;
		}
		//cerr<<i<<" "<<ans<<"\n";
		for(int j=1;j<=n;j++) son1[j].clear(),son2[j].clear();
	}
}

int main(){
//	freopen("A.in","r",stdin);
//	freopen("A.out","w",stdout);
	read(T);
	while(T--){
		read(n),read(k);
		for(int i=1;i<n;i++){
			int x,y;
			read(x),read(y);
			ver[x].push_back(y);
			ver[y].push_back(x);
		}
		for(int i=1;i<=n;i++) read(a[i]);
		solve();
		cout<<ans<<"\n";
		for(int i=1;i<=n;i++) ver[i].clear();
	}
	return 0;
}



/*

1
3 0
1 2
2 3
1 2 3


1
6 -2
1 2
2 3
3 4
4 5
3 6
2 2 3 4 4 3



*/


