#include<bits/stdc++.h>
#define ci const int
#define ll long long
using namespace std;
int read(){
	char ch=getchar();int res=0,fl=1;
	while(ch<'0'||ch>'9')fl=ch=='-'?-1:1,ch=getchar();
	while(ch>='0'&&ch<='9')res=(res<<1)+(res<<3)+(ch^48),ch=getchar();
	return res*fl;
}
void out(ci x){
	if(x<0)putchar('-'),out(-x);
	else{
		if(x>9)out(x/10);
		putchar(x%10+48);
	}
}
ci N=2005,mod=1e9+7;
inline void add(int &x,ci v){
	x+=v,x-=x<mod?0:mod;
}
inline void sub(int &x,ci v){
	x-=v,x+=x<0?mod:0;
}
int n,k,rt,dis[N][N],a[N],u,nd1[N][N],nd2[N][N],st[N],ans,dp[N][N],id[N],t[N];
inline bool cmp(ci x,ci y){
	return a[x]<a[y];
}
vector<int>g[N];
void dfs(ci x,ci fa,ci dep){
	st[dep]=x;
	if(u>=0){
		if(dep==abs(a[x]-a[rt])+2*u){
			nd1[x][rt]=st[dep-u];
			if(dep-u-1>=0)nd2[x][rt]=st[dep-u-1];
		}
	}
	if(x<rt&&dep+k==abs(a[x]-a[rt]))++ans;
	for(int y:g[x])
		if(y!=fa)
			dfs(y,x,dep+1);
}
pair<int,int>p[N];
void Work(){
	n=read(),k=read(),u=-k/2,ans=n;
	for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)dp[i][j]=0,nd1[i][j]=nd2[i][j]=-1;
	for(int i=1;i<=n;++i)t[i]=0;
	for(int i=1;i<=n;++i)g[i].clear();
	for(int i=1,x,y;i<n;++i)
		x=read(),y=read(),
		g[x].push_back(y),
		g[y].push_back(x);
	for(int i=1;i<=n;++i)a[i]=read();
	for(int i=1;i<=n;++i)id[i]=i;
	sort(id+1,id+n+1,cmp);
	for(rt=1;rt<=n;++rt)dfs(rt,0,0);
	if(k<=0&&k%2==0){
		ans=n;
		for(int i=1;i<=n;++i)
			for(int j=i+1;j<=n;++j)
				if(nd1[id[i]][id[j]]!=-1)
					dp[i][j]=1;
		// for(int i=1;i<=n;++i)
		// 	for(int j=i+1;j<=n;++j){
		// 		if(dp[i][j]==0)continue;
		// 		for(int k=j+1;k<=n;++k)
		// 			if(nd1[id[k]][id[j]]!=-1){
		// 				if(nd2[id[j]][id[i]]!=nd2[id[j]][id[k]])add(dp[j][k],dp[i][j]);
		// 			}
		// 	}
		for(int j=1;j<=n;++j){
			int len=0;
			for(int i=1;i<=n;++i)
				if(i!=j&&nd1[id[i]][id[j]]!=-1)
					p[++len]=make_pair(nd1[id[j]][id[i]],i);
			sort(p+1,p+len+1);
			for(int l=1;l<=len;++l){
				int r=l;
				while(r+1<=len&&p[l].first==p[r+1].first)++r;
				int sum=0;
				for(int x=l;x<=r;++x){
					ci i=p[x].second;
					if(i<j){
						add(sum,dp[i][j]);
						add(t[nd2[id[j]][id[i]]],dp[i][j]);
					}
				}
				for(int x=l;x<=r;++x){
					ci k=p[x].second;
					if(k>j){
						add(dp[j][k],sum);
						assert(nd2[id[j]][id[k]]!=-1);
						sub(dp[j][k],t[nd2[id[j]][id[k]]]);
					}
				}
				for(int x=l;x<=r;++x){
					ci i=p[x].second;
					if(i<j)t[nd2[id[j]][id[i]]]=0;
				}
				l=r;
			}
			// int sum=0;
			// for(int i=1;i<j;++i){
			// 	if(!dp[i][j])continue;
			// 	add(sum,dp[i][j]);
			// 	assert(nd2[id[j]][id[i]]!=-1);
			// 	add(t[nd2[id[j]][id[i]]],dp[i][j]);
			// }
			// for(int k=j+1;k<=n;++k)
			// 	if(nd1[id[k]][id[j]]!=-1){
			// 		add(dp[j][k],sum);
			// 		assert(nd2[id[j]][id[k]]!=-1);
			// 		sub(dp[j][k],t[nd2[id[j]][id[k]]]);
			// 	}
		}
		for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)add(ans,dp[i][j]);
	}
	printf("%d\n",ans);

}
int main(){
	for(int T=read();T;--T)Work();
	return 0;
}
/*
3
3 0
1 2
2 3
1 2 3
3 1
1 2
2 3
-1 1 2
4 -2
1 2
2 3
2 4
0 1 0 0

*/