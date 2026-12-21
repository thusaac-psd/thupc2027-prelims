#include<bits/stdc++.h>
namespace xcy{
const int MAXN=100005;
const int MAXM=MAXN*36; 
const int B=200;
typedef long long ll;
typedef std::pair<ll,ll> sp;
const ll INF=0x3f3f3f3f3f3f3f3f;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define ppb pop_back
#define vc std::vector
ll q[MAXN][3],ans[MAXN],c[MAXN],t[MAXN],ttv[MAXN<<1],
   vis[MAXN<<1],fn[MAXN],tm[MAXN<<1],pid[MAXN],v[2*B+5],va[2*B+5],val0[MAXN<<1],
   ptl[MAXN],rt[MAXN<<1],ls[MAXM],rs[MAXM],fa[MAXM],sum[MAXM],mx[MAXM],fl[MAXM],num,
   tcnt,n,m,i,j,k,l;
std::map<sp,ll>unim;std::set<sp>uni;

namespace FIO{char B[1<<20],*S=B,*T=B;}
#define getchar() (FIO::S==FIO::T&&(FIO::T=(FIO::S=FIO::B)+fread(FIO::B,1,1<<20,stdin),FIO::S==FIO::T)?EOF:*FIO::S++)
inline void fread(ll &X){ll A=1;X=0;char C=getchar();while(!isdigit(C)&&C!='-')C=getchar();if(C=='-')A=-1,C=getchar();while(isdigit(C))X=(X<<1)+(X<<3)+(C^48),C=getchar();X*=A;}
inline void fout(ll X,char Ch=' '){if(X<0)putchar('-'),X=-X;if(!X){putchar('0'),putchar(Ch);return;}char C[25]{};int Len=0;while(X)C[++Len]=X%10+'0',X/=10;for(;Len;--Len)putchar(C[Len]);putchar(Ch);}
inline void mrg(const ll &N)
{
	sum[N]=sum[ls[N]]+sum[rs[N]],
	mx[N]=std::max(mx[ls[N]],sum[ls[N]]+mx[rs[N]]);
	//fout(N),fout(sum[N]),fout(mx[N],'\n');
}
inline void build(const ll &N,const ll &L,const ll &R)
{
	if(L==R){ptl[L]=N,sum[N]=mx[N]=1-fn[L];return;}
	ll M=L+R>>1;
	ls[N]=++num,fa[num]=N,build(ls[N],L,M);
	rs[N]=++num,fa[num]=N,build(rs[N],M+1,R);
	mrg(N);
}
inline ll mdf(ll N,const ll L,const ll &V,const ll &M)
{
	ll Nw=++num,Fa,Fl=1;ptl[L]=Nw;
	sum[Nw]=mx[Nw]=sum[N]+V;
	if(fl[N])fl[Nw]=fl[N],Fl=0;
	while(fa[N])
	{
		fa[Nw]=Fa=++num;
		if(ls[fa[N]]==N)
			 ls[Fa]=Nw,rs[Fa]=rs[fa[N]],fa[rs[fa[N]]]=Fa;
		else ls[Fa]=ls[fa[N]],rs[Fa]=Nw,fa[ls[fa[N]]]=Fa;
		N=fa[N],Nw=Fa;if(Fl)mrg(Nw);
		if(fl[N])fl[Nw]=fl[N],Fl=0;
	}
	return Nw;
}
inline void get(const ll &N)
{
	if(fl[N]){v[fl[N]]=mx[N],va[fl[N]+1]=sum[N];return;}
	get(ls[N]),get(rs[N]);
}
inline void solve(ll QL,ll QR)
{
	//fout(QL),fout(QR,'\n');
	ll I,J,K,L,R,M=0,T=0,X;
	memset(fn,0,sizeof(fn));
	memset(vis,0,sizeof(vis));
	memset(ls,0,(num+3)*8);memset(rs,0,(num+3)*8);
	memset(fa,0,(num+3)*8);memset(fl,0,(num+3)*8);
	for(I=1;I<=n;++I)++fn[c[I]],vis[t[I]]=I;
	for(I=QL+1;I<=QR;++I)vis[q[I][2]]=n+I;
	memset(pid,0,sizeof(pid));pid[0]=pid[n]=1;
	for(num=1,I=QL+1;I<=QR;++I)
		J=c[q[I][0]],num+=(!pid[J]),pid[J]=1,
		J=q[I][1],num+=(!pid[J]),pid[J]=1;
	for(I=0,L=0;I<=n;pid[I]=M,++I)if(pid[I])
		{if(I)fl[M]=M,build(M,L,I-1),L=I;if(I<n)++M;}
	std::vector<ll>V;for(I=1;I<=M;++I)V.emb(I);
	while(V.size()>1)
	{
		std::vector<ll>Nx;
		for(I=0;I<V.size();I+=2)
		{
			if(I+1==V.size()){Nx.emb(V[I]);break;}
			++num,fa[num]=0,Nx.emb(num);
			ls[num]=V[I],fa[V[I]]=num;
			rs[num]=V[I+1],fa[V[I+1]]=num;
		}
		std::swap(V,Nx);
	}
	//for(I=0;I<=n;++I)fout(pid[I]);putchar('\n');
	//for(I=0;I<n;++I)fout(ptl[I]);putchar('\n');
	rt[0]=V[0],val0[0]=0;
	for(I=1;I<=tcnt;++I)if(vis[I])
	{
		tm[++T]=I,val0[T]=val0[T-1];
		if(vis[I]>n){rt[T]=rt[T-1];continue;}
		--val0[T];J=vis[I];
		if(c[J]==n)rt[T]=rt[T-1];
		else rt[T]=mdf(ptl[c[J]],c[J],1,M);
	}
	//for(I=1;I<=num;++I)fout(I),fout(ls[I]),fout(rs[I]),fout(fl[I]),fout(fa[I],'\n');
	memset(vis,0,sizeof(vis));
	for(I=QL;I<=QR;++I)
	{
		L=0,R=T;while(L<R)
		{
			X=L+R>>1;va[1]=val0[X],get(rt[X]);
			for(J=I;J>QL;--J)if(!vis[K=q[J][0]])
			{
				vis[K]=1;
				if(t[K]<=tm[X])++va[1];
				else if(c[K]<n)++va[pid[c[K]]];
				if(q[J][2]<=tm[X])--va[1];
				else if(q[J][1]<n)--va[pid[q[J][1]]];
			}
			for(J=1,K=0;J<=M;++J)
				{K+=va[J];if(v[J]+K>0){L=X+1;goto nxt;}}
			R=X;nxt:{}
			for(J=I;J>QL;--J)vis[q[J][0]]=0;
		}
		ans[I]=ttv[tm[L]];if(ans[I]==INF)ans[I]=-1;
	}
	for(I=QL+1;I<=QR+1;++I)J=q[I][0],c[J]=q[I][1],t[J]=q[I][2];//fout(rt[L],'\n');
}

int mian()
{
	fread(n),fread(m);
	for(i=1;i<=n;++i)fread(j),fread(k),
		j=std::min(j,n),k=(k<0?INF:k),uni.emp(k,i),
		c[i]=j,t[i]=k;
	for(i=1;i<=m;++i)fread(l),fread(j),fread(k),
		j=std::min(j,n),k=(k<0?INF:k),uni.emp(k,n+i),
		q[i][0]=l,q[i][1]=j,q[i][2]=k;
	tcnt=0;for(auto I:uni)unim[I]=++tcnt,ttv[tcnt]=I.fi;
	for(i=1;i<=n;++i)t[i]=unim[{t[i],i}];
	for(i=1;i<=m;++i)q[i][2]=unim[{q[i][2],n+i}];
	for(i=0;i<=m;i=j+1)j=std::min(m,i+B-1),solve(i,j);
	for(i=0;i<=m;++i)fout(ans[i],'\n');
    return 0;
}}
int main(){return xcy::mian();}
