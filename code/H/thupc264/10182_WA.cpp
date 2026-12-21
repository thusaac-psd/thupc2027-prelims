#include<iostream>
#define int long long
#define ll long long
using namespace std;
namespace shik{
	const int N=2e6+5;
	struct info{
		ll ma,cma;
		void merge(int v)
		{
			if(v>ma)cma=ma,ma=v;
			else if(v>cma)cma=v;
		}
		void merge(info v)
		{
			merge(v.ma);
			merge(v.cma);
		}
		info(){ma=cma=-1e18;}
	};
	struct edge{
		int x,y;
	}q[N<<2];
	int a[N],k[N],ora[N];
	int tot=0;
	ll ans=0;
	inline char gc()
	{
		static char buf[1<<16],*S,*T;
		if(S==T)
		{
			T=(S=buf)+fread(buf,1,1<<16,stdin);
			if(S==T)return EOF;
		}
		return *(S++);
	}
	#define getchar gc
	inline int read()
	{
		int y=0,q=1;
		char h=getchar();
		while(h<'0'||h>'9'){if(h=='-')q=-1;h=getchar();}
		while(h>='0'&&h<='9')y=y*10+h-'0',h=getchar();
		return y*q;
	}
	void add(int x,int y)
	{
		q[++tot]=(edge){k[x],y};
		k[x]=tot;
	}
	void dfs(int x,int fa)
	{
		for(int i=k[x];i;i=q[i].x)
		{
			int y=q[i].y;
			if(y==fa)continue;
			a[y]-=ora[x];
			dfs(y,x);
		}
	}
	pair<info,info> dfs2(int x,int fa)
	{
		info c,d;
		for(int i=k[x];i;i=q[i].x)
		{
			int y=q[i].y;
			if(y==fa)continue;
			pair<info,info> tmp=dfs2(y,x);
			c.merge(tmp.first),d.merge(tmp.second);
		}
		if(c.ma<0&&d.ma<0)
		{
			c.ma=0;
			d.ma=0;
		}
		if(a[x]<0)
		{
			ll mi=min((ll)-a[x],d.ma);
			ans+=mi;
			a[x]+=mi;
			d.ma-=mi;
			d.cma-=mi;
			c.ma-=a[x];
			c.cma-=a[x];
		}
		else 
		{
			ll mi=min((ll)a[x],c.ma);
			ans+=mi;
			a[x]-=mi;
			c.ma-=mi;
			c.cma-=mi;
			d.ma+=a[x];
			d.cma+=a[x];
		}
		
		
		return make_pair(c,d);
	}
	inline int abss(int x){return x<0?-x:x;}
	int main()
	{
		int t=read();
		while(t--)
		{
			int n=read();
			ans=0;
			tot=0;
			for(int i=1;i<=n;i++)a[i]=read(),ora[i]=a[i],k[i]=0;
			for(int x,y,i=1;i<n;i++)x=read(),y=read(),add(x,y),add(y,x);
			dfs(1,0);
//			for(int i=1;i<=n;i++)ans+=abss(a[i]);
			pair<info,info> tmp=dfs2(1,0);
			info c=tmp.first,d=tmp.second;
			if(c.cma<0)c.cma=0;
			if(d.cma<0)d.cma=0;
//			cout<<ans<<" "<<c.ma<<" "<<c.cma<<" "<<d.ma<<" "<<d.cma<<"!\n";
			ans+=c.ma-c.cma;
			ans+=d.ma-d.cma;
			ans+=2*max(d.cma,c.cma); 
			cout<<ans<<"\n";
		}
		return 0;
	}
}
signed main()
{
	return shik::main();
}
