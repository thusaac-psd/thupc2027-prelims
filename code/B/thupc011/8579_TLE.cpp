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
char *ss[N+3];
unordered_map<int,int> mp;
int to[N],nxt[N],head[N],cnt,ec;
int Head[N],Nxt[N],To[N];
int len[N],pre[N];
char s[N];
int Ec;
bitset<N> vis,ed;
int f[N];
#define cl(x) memset(x,0,sizeof(x))


int hto(int x){if(!mp.count(x)) 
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
int solve(int d){
	mp.clear();
	cl(to);cl(nxt),cl(head),cnt=0,ec=0;
	cl(head),cl(len),cl(pre),cl(Head);cl(f);
	vis.reset();ed.reset();
	
	
	mp[0]=0;
	int last=0,L=0;
	
	

	for(int i=1; i<=n; ++i)
	{
		int m=tmp[i];
		for(int j=1; j<=m; ++j) s[j]=ss[i][j];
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
	}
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
				
				if(++u>=100) exit(0);
				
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

	// printf("%d\n",ans);
	return ans;
}

signed main()
{
	
	
	for(int i=1; i<=n; ++i)
	{
		scanf("%s",s+1);
		int m=strlen(s+1);
		ss[i]=new char[m+1];
		for(int j=1; j<=m; ++j) ss[i][j]=s[j];
		tmp[i]=m;
	}
int qwq=solve(0);

	printf("%d\n",min(qwq,solve(1)));
	return 0;
}