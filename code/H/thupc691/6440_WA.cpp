#include <bits/stdc++.h>
using namespace std;

const int N=2e6+10;

struct Node{
	int id,val;
	bool operator<(Node x){
		return val>x.val;
	} 
}p[N];

int T,n,a[N],mx[N],c[N],b[N];
long long ans;
vector<int> e[N];

void dfs(int x,int fa){
	mx[x]=max(a[x],0);
	for(int y:e[x])
		if(y!=fa){
			dfs(y,x);
			mx[x]=max(mx[x],mx[y]);
		}
	c[x]=mx[x]-a[x];
}

void dfs2(int x,int fa){
	if(fa){
		c[x]=max(c[x],min(c[fa],c[x]+mx[fa]-mx[x]));
		mx[x]=a[x]+c[x];
	}
	for(int y:e[x])
		if(y!=fa)
			dfs2(y,x);
}

int main(){
	scanf("%d",&T);
	while(T--){
		for(int i=1;i<=n;i++) e[i].clear();
		scanf("%d",&n);
		int rt=1;
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			if(a[i]>a[rt]) rt=i;
		}
		for(int i=1,u,v;i<n;i++){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(rt,0);
		dfs2(rt,0);
		ans=mx[rt];
		for(int i=1;i<=n;i++) p[i]={i,c[i]},b[i]=false;
		sort(p+1,p+n+1);
		int cnt=0;
		p[n+1].val=0;
		for(int i=1;i<=n;i++){
			int x=p[i].id;
			b[x]=true;
			cnt++;
			for(int j:e[x])
				if(b[j])
					cnt--;
			ans+=1ll*cnt*(p[i].val-p[i+1].val);
			//printf("%d\n",cnt);
		}
		printf("%lld\n",ans);
	}
	return 0;
}