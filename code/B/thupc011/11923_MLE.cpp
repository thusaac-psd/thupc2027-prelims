#include<bits/stdc++.h>
// #pragma GCC optimize("O3")
// #pragma GCC optimize("unroll-loops")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,tune=native")
using namespace std;
inline int read(){
   int s=0,w=1;
   char ch=getchar();
   while(ch<'0'||ch>'9'){if(ch=='-')w=-1;ch=getchar();}
   while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
   return s*w;
}
char __ST;
const int N=1.51e7,p=1019260817,ba=13131;
int sb[N],sc[N];
// unordered_map<int,int> mp;
int to[N],nxt[N],head[N*2],cnt,ec;
int Head[N],Nxt[N*2],To[N*2];
int len[N*2],pre[N*2];
char s[N];
int Ec;
bitset<N*2> vis,ed;
#define cl(x) memset(x,0,sizeof(x))

#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
gp_hash_table<int, int> mp;
int hto(int x){if(x==0) return 0;if(!mp[x]) 
return mp[x]=++cnt;
else return mp[x];}
// const int S=1<<25;
	// int from[S],mem[S];
// 
// int hto(int x){if(x==0) return 0;
// int y=x;y&=(S-1);
// while(from[y]&&from[y]!=x)y=(y+1)&(S-1);
// if(from[y]) return mem[y];
// from[y]=x;
// return mem[y]=++cnt;
// }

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
// double ST=clock();
int solve(int d){
	// mp.clear();cnt=0;
	if(d==1){
	cl(to);
	cl(nxt),cl(head),ec=0;Ec=0;
	cl(head),cl(len),cl(pre),cl(Head);
	vis.reset();ed.reset();}
	
	
	// mp[0]=0;
	int last=0,L=0;
	
	

	for(int i=1; i<=n; ++i)
	{
		if(d==0)
		{
			scanf("%s",s+1);
		int m=strlen(s+1);	
		// int m=10000;
		// for(int j=1; j<=m; ++j) 
		// if(j>=1&&j<=m) s[j]=rand()%26+'a';
		// else s[j]='a';
		
		tmp[i]=tmp[i-1]+m;
		for(int j=1; j<=m; ++j)
			b[j]=(1ll*ba*b[j-1]+s[j])%p;
		// printf("+ %d\n",hto(b[m]));
		if(ed[hto(b[m])]);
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
		for(int j=1; j<=m; ++j)
		// printf("%d ",hto(c[j])),
			c[j]=hto(c[j]),len[c[j]]=m-j+1,
			add(c[j],c[1]);
		// puts("");
		last=c[1];
		
		// sb[i]=new int[m];
		// sc[i]=new int[m];
		for(int j=1; j<=m; ++j) sb[tmp[i-1]+j]=b[j];
		for(int j=1; j<=m; ++j) sc[tmp[i-1]+j]=c[j];
		}
		else
		{
			
			
		int m=tmp[i]-tmp[i-1];
		
		for(int j=1; j<=m; ++j)
			b[m+1-j]=sc[tmp[i-1]+j];
		for(int j=1; j<=m; ++j)
			c[m+1-j]=sb[tmp[i-1]+j];
			
		if(ed[b[m]]) continue;
		else ed[b[m]]=1,++L;
		for(int j=1; j<=m; ++j)
			len[b[j]]=j,pre[b[j]]=b[j-1];
		for(int j=1; j<=m; ++j)
			len[c[j]]=m-j+1,add(c[j],c[1]);
		last=c[1];
		
			
		}
		
		
		
		
	}
	// mp.clear();
	gp_hash_table<int,int>().swap(mp);
	
	// cerr<<(clock()-ST)/CLOCKS_PER_SEC<<endl;
	
	memset(b,0,sizeof(b)),memset(c,0,sizeof(c));
	if(L==1){printf("%d\n",tmp[1]);exit(0);}

	int ans=N;
	// printf("last=%d\n",last);
		Add(N-1,last);
			int u=0;


		for(int i=N-1; i>=0; --i)
		{
			while(Head[i])
			{
				int x=To[Head[i]];
				Head[i]=Nxt[Head[i]];
				if(vis[x]) continue;
				
				vis[x]=1;
				if(ed[x]) ans=min(ans,i),--L;
				// printf("cur %d len=%d\n",x,f[x]);
				
				if(pre[x]) Add(min(i,len[pre[x]]),pre[x]);
					// printf("qwq=%d %d\n",pre[6],len[pre[6]]);
				
				// if(++u>=100) exit(0);
				
				for(int j=head[x]; j; j=nxt[j])
					Add(min(i,len[to[j]]),to[j]);
			}
		}if(L) puts("0"),exit(0);
		
	
		// printf("%d\n",ec);
// cerr<<(clock()-ST)/CLOCKS_PER_SEC<<endl;
	// printf("%d\n",ec);
	return ans;
}

char __ED;
signed main()
{
	// printf("%ld\n",(&__ED)-(&__ST));
	
int qwq=solve(0);

	printf("%d\n",min(qwq,solve(1)));
	return 0;
}