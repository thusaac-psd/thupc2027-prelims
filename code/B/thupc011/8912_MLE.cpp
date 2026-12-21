#include<bits/stdc++.h>
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,tune=native")
using namespace std;
inline int read(){
   int s=0,w=1;
   char ch=getchar();
   while(ch<'0'||ch>'9'){if(ch=='-')w=-1;ch=getchar();}
   while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
   return s*w;
}
const int N=1.51e7,p=1019260817,ba=13131;
int *sb[N+3],*sc[N+3];
// unordered_map<int,int> mp;
int to[N],nxt[N],head[N],cnt,ec;
int Head[N],Nxt[N],To[N];
int len[N],pre[N];
char s[N];
int Ec;
bitset<N> vis,ed;
int f[N];
#define cl(x) memset(x,0,sizeof(x))

#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
gp_hash_table<int, int> mp;
int hto(int x){if(x==0) return 0;if(!mp[x]) 
return mp[x]=++cnt;
else return mp[x];}

void Add(int x,int y)
{
	// printf("add %d %d\n",x,y);
	// printf("add %d len=%d\n",y,x);
	To[++Ec]=y,Nxt[Ec]=Head[x],Head[x]=Ec;
}
void add(int x,int y)
{
	
	to[++ec]=y,nxt[ec]=head[x],head[x]=ec;
	// to[1][++ec]=x,nxt[1][ec]=head[1][y],head[1][y]=ec;
}
#define b Head
#define c Nxt
int tmp[N];

int n=read();
double ST=clock();
int solve(int d){
	// mp.clear();cnt=0;
	cl(to);
	cl(nxt),cl(head),ec=0;
	cl(head),cl(len),cl(pre),cl(Head);cl(f);
	vis.reset();ed.reset();
	
	
	mp[0]=0;
	int last=0,L=0;
	
	

	for(int i=1; i<=n; ++i)
	{
		if(d==0)
		{
			scanf("%s",s+1);
		int m=strlen(s+1);	
		tmp[i]=m;
		if(d) reverse(s+1,s+m+1);
		for(int j=1; j<=m; ++j)
			b[j]=(1ll*ba*b[j-1]+s[j])%p;
		// printf("+ %d\n",hto(b[m]));
		if(ed[hto(b[m])]) continue;
		else ed[hto(b[m])]=1,++L;
		// printf("arr ");
		for(int j=1; j<=m; ++j)
		// printf("%d ",hto(b[j])),
			
			b[j]=hto(b[j]),len[b[j]]=j,pre[b[j]]=b[j-1];
		// puts("");
		// printf("qwq=%d %d\n",pre[6],len[pre[6]]);
		// printf("ed=%d\n",b[m]);
		
		c[m+1]=0;
		for(int j=m,w=1; j>=1; --j,w=1ll*ba*w%p)
			c[j]=(1ll*w*s[j]+c[j+1])%p;
		for(int j=1; j<=m+1; ++j)
		// printf("%d ",hto(c[j])),
			c[j]=hto(c[j]),len[c[j]]=m-j+1,
			add(c[j],c[1]);
		// puts("");
		last=c[1];
		
		sb[i]=new int[m];
		sc[i]=new int[m];
		for(int j=1; j<=m; ++j) sb[i][j-1]=b[j];
		for(int j=1; j<=m; ++j) sc[i][j-1]=c[j];
		}
		else
		{
			
			
		int m=tmp[i];
		
		for(int j=1; j<=m; ++j)
			b[m+1-j]=sc[i][j-1];
		for(int j=1; j<=m; ++j)
			c[m+1-j]=sb[i][j-1];
			
		if(ed[b[m]]) continue;
		else ed[b[m]]=1,++L;
		for(int j=1; j<=m; ++j)
			len[b[j]]=j,pre[b[j]]=b[j-1];
		for(int j=1; j<=m+1; ++j)
			len[c[j]]=m-j+1,add(c[j],c[1]);
		last=c[1];
		
			
		}
		
		
		
		
	}
	
	// cerr<<(clock()-ST)/CLOCKS_PER_SEC<<endl;
	
	memset(b,0,sizeof(b)),memset(c,0,sizeof(c));
	if(L==1){printf("%d\n",tmp[1]);exit(0);}

	int ans=N;
	// printf("last=%d\n",last);
		memset(f,0,sizeof(f));
		memset(Head,0,sizeof(Head));
		Ec=0;
		vis.reset();Add(N-1,last);
			int u=0;


		for(int i=N-1; i>=0; --i)
		{
			while(Head[i])
			{
				int x=To[Head[i]];
				Head[i]=Nxt[Head[i]];
				if(vis[x]) continue;
				
				vis[x]=1,f[x]=i;
				// printf("cur %d len=%d\n",x,f[x]);
				
				if(pre[x]) Add(min(f[x],len[pre[x]]),pre[x]);
					// printf("qwq=%d %d\n",pre[6],len[pre[6]]);
				
				// if(++u>=100) exit(0);
				
				for(int j=head[x]; j; j=nxt[j])
					Add(min(f[x],len[to[j]]),to[j]);
			}
		}
	
		for(int i=0; i<N; ++i) if(ed[i]) 
		{
		// printf("%d %d\n",i,f[i]),
		ans=min(ans,f[i]);
			// if(++u>=100) exit(0);
		}
// cerr<<(clock()-ST)/CLOCKS_PER_SEC<<endl;
	// printf("%d\n",ans);
	return ans;
}

signed main()
{
	
	
int qwq=solve(0);

	printf("%d\n",min(qwq,solve(1)));
	return 0;
}