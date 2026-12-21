#include<bits/stdc++.h>
#define N 2020
#define mod 1000000007
int read()
{
    int x=0,f=0; char ch=getchar();
    while(ch<'0'||ch>'9')f|=ch=='-',ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return f?-x:x;
}

int Add(int x,int y){return x+y<mod?x+y:x+y-mod;}
int Sub(int x,int y){return x<y?x-y+mod:x-y;}
void Pls(int &x,int y){x=Add(x,y);}
void Dec(int &x,int y){x=Sub(x,y);}
int Mul(int x,int y){long long r=1ll*x*y; return r<mod?r:r%mod;}
int power(int x,int p){int r=1; for(;p;p>>=1,x=Mul(x,x))if(p&1)r=Mul(r,x); return r;}

int n,k,a[N],ans,B;
std::vector<int>G[N];

void add(int u,int v){G[u].push_back(v),G[v].push_back(u);}

void dfs(int u,int fa,int dis,int av)
{
	if(dis+k==abs(av-a[u])) ++ans;
	for(auto v:G[u]) if(v!=fa)
		dfs(v,u,dis+1,av);
}

int ys1[N],m1,ys2[N],m2,dep[N],fat[N];

void dfs1(int u,int fa=0)
{
	fat[u]=fa;
	dep[u]=dep[fa]+1;
	ys1[++m1]=a[u]+dep[u];
	ys2[++m2]=a[u]-dep[u];
	for(auto v:G[u]) if(v!=fa)
		dfs1(v,u);
}

int d1[N][N],d2[N][N];
int f[N][N],g[N][N];

void dfs2(int u)
{
	std::vector<int>sons;
	sons.push_back(0);
	for(auto v:G[u]) if(v!=fat[u]) dfs2(v),sons.push_back(v);
	for(int i=1;i<=n;++i) f[i][u]=g[i][u]=0;
	static int pre[N],suf[N];
	for(int j=1,i,v;j<=m1;++j)
	{
		pre[0]=suf[sons.size()]=1;	
		for(i=1;i<sons.size();++i)
		{
			v=sons[i];
			pre[i]=Mul(pre[i-1],d1[j][v]+1);
		}
		for(i=sons.size()-1;i;--i)
		{
			v=sons[i];
			suf[i]=Mul(suf[i+1],d1[j][v]+1);
		}
		for(i=1;i<sons.size();++i)
		{
			v=sons[i];
			Pls(f[j][u],Mul(f[j][v],Mul(pre[i-1],suf[i+1])));
		}
		Pls(f[j][u],Sub(suf[1],1));
	}

	for(int j=1,i,v;j<=m2;++j)
	{
		pre[0]=suf[sons.size()]=1;	
		for(i=1;i<sons.size();++i)
		{
			v=sons[i];
			pre[i]=Mul(pre[i-1],d2[j][v]+1);
		}
		for(i=sons.size()-1;i;--i)
		{
			v=sons[i];
			suf[i]=Mul(suf[i+1],d2[j][v]+1);
		}
		for(i=1;i<sons.size();++i)
		{
			v=sons[i];
			Pls(g[j][u],Mul(g[j][v],Mul(pre[i-1],suf[i+1])));
		}
		Pls(g[j][u],Sub(suf[1],1));
	}
}

int A[N],ma,p[N],dfn[N],dfc;

void dfs3(int u,int fa=0,int dis=0)
{
	if(dis==B) dfn[u]=dfc;
	for(auto v:G[u]) if(v!=fa) dfs3(v,u,dis+1);
}

void cmin(int &x,int y){x>y?x=y:0;}

void dfs4(int u)
{
	std::vector<int>sons;
	for(auto v:G[u]) if(v!=fat[u]) dfs4(v),sons.push_back(v);
	for(int i=1;i<=n;++i) f[i][u]=g[i][u]=0;
	 for(auto v:sons) for(int i=1;i<=n;++i)
		Pls(f[i][u],f[i][v]),Pls(g[i][u],g[i][v]);
	// ans=0;
	int i=1,j=1;
	while(i<=m1&&j<=m2)
	{
		if(ys1[i]-dep[u]==ys2[j]+dep[u])
		{
			Pls(ans,Mul(Mul(f[i][u],g[j][u]),1+(ys1[i]-dep[u]==a[u])));
			for(auto v:sons) Dec(ans,Mul(Mul(f[i][v],g[j][v]),1+(ys1[i]-dep[u]==a[u])));
			++i,++j;
		}else if(ys1[i]-dep[u]<ys2[j]+dep[u]) ++i;
		else ++j;
	}
	int p1=std::lower_bound(ys1+1,ys1+1+m1,a[u]+dep[u])-ys1;
	Pls(ans,f[p1][u]);
	int p2=std::lower_bound(ys2+1,ys2+1+m2,a[u]-dep[u])-ys2;
	Pls(ans,g[p2][u]);

	f[p1][u]=Add(Mul(f[p1][u],2),1);
	g[p2][u]=Add(Mul(g[p2][u],2),1);

	// printf("[%d, %d]\n",u,ans);
}

void work()
{
	n=read(),k=read();
	for(int i=1;i<=n;++i) G[i].clear();
	for(int i=1;i<n;++i) add(read(),read());
	for(int i=1;i<=n;++i) a[i]=read();
	std::iota(p+1,p+1+n,1);
	std::sort(p+1,p+1+n,[&](int x,int y){return a[x]<a[y];});
	if(k>0||k%2!=0)
	{
		ans=0;
		for(int i=1;i<=n;++i) dfs(i,0,0,a[i]);
		printf("%d\n",ans/2+n);
		return;
	}
	B=(-k)/2;
	m1=m2=0;
	dfs1(1);
	std::sort(ys1+1,ys1+1+m1);
	std::sort(ys2+1,ys2+1+m2);
	m1=std::unique(ys1+1,ys1+1+m1)-ys1-1;
	m2=std::unique(ys2+1,ys2+1+m2)-ys2-1;
	if(!B) 
	{
		ans=n;
		dfs4(1);
		printf("%d\n",ans);
		return;
	}
	for(int i=1,j;i<=n;++i)for(j=1;j<=n;++j)
		d1[i][j]=d2[i][j]=0;

	for(int i=1,p,j,x;i<=n;++i)
	{
		if(dep[i]<B) continue;
		x=i;
		for(j=1;j<B;++j) x=fat[x];
		p=std::lower_bound(ys1+1,ys1+1+m1,a[i]+dep[i])-ys1;
		++d1[p][x];
		p=std::lower_bound(ys2+1,ys2+1+m2,a[i]-dep[i])-ys2;
		++d2[p][x];
	}
	
	dfs2(1);
	long long ans=n;
	for(int x=1;x<=n;++x)
	{
		ma=0,++dfc;
		if(x!=1)
		{
			dfs3(fat[x],x,1);
			for(int i=1;i<=n;++i) if(dfn[p[i]]==dfc)
				A[++ma]=a[p[i]];
		}
		int i=1,j=1,k=1;
		while(i<=m1||j<=m2||k<=ma)
		{
			int w=2e9;
			if(i<=m1) cmin(w,ys1[i]-dep[x]-B);
			if(j<=m2) cmin(w,ys2[j]+dep[x]+B);
			if(k<=ma) cmin(w,A[k]);
			int p1=0,p2=0,c=0;
			if(i<=m1&&w==ys1[i]-dep[x]-B) p1=i++;
			if(j<=m2&&w==ys2[j]+dep[x]+B) p2=j++;
			while(k<=ma&&w==A[k]) ++c,++k;

			long long f00=c+1,f10=0,f01=0,f11=0;
			int su=0,sd=0,sc=c;

			for(auto v:G[x]) if(v!=fat[x])
			{
				int k=p1?d1[p1][v]:-1;
				if(!~k) k=p2?d2[p2][v]:0;
				int c=Add(k,1),u=p1?f[p1][v]:0,d=p2?g[p2][v]:0;

				
				Pls(sc,k),Pls(su,u),Pls(sd,d);

				f11=(f11*c+f01*u+f10*d)%mod;
				f01=(f01*c+f00*d)%mod;
				f10=(f10*c+f00*u)%mod;
				f00=f00*c%mod;
                // ans++;
			}

			ans+=f11+f01+f10+f00-sd-su-sc-1;
			// Pls(ans,f11);
			// Pls(ans,Sub(f01,sd));
			// Pls(ans,Sub(f10,su));
			// Pls(ans,Sub(f00,sc+1));
		}
		
	}

	printf("%lld\n",(ans%mod+mod)%mod);
}

main()
{
	for(int t=read();t--;work());
}