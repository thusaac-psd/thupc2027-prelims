#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1.5e5+5,S=1.5e7+5,V=N+S,H=5e5+10,mod1=1e9+7,mod2=1e9+9;
int n,len[N],maxk,a[N];
string s[N];
bool cmp(int x,int y)
{
	return len[x]>len[y];
}
struct Edge{
	int u,v,nxt;
}e[2*S];

ll b1,b2;
int pre1[N],pre2[N],suf1[N],suf2[N],tot,cnt,pos[S],head[V],q[V],l,r,num;
int h[H],ne[N],id[N],same[N];
bool vis[V];
void save(int u,int v)
{
	++cnt;
	e[cnt].u=u;
	e[cnt].v=v;
	return;
}
int findpre(int x,int y)
{
	int p=x%H;
	for(int i=h[p];i;i=ne[i])
	{
		if(pre1[i]==x&&pre2[i]==y)return i;
	}
	return 0;
}

string ss[N];
int sh[N],sn[N],tmp[N],bel[2][N],siz[3*N];
int group(int x,int d)
{
	int *p=d?sn:same;
	if(!p[x])return x;
	int f=bel[d][x],sum=0;
	for(int i=x;i;i=p[i])++sum;
	if(sum==siz[f])return f;
	siz[++tot]=sum;
	if(f)
	{
		if(d)save(tot,f);
		else save(f,tot);
	}
	for(int i=x;i;i=p[i])bel[d][i]=tot;
	return tot;
}
void buildhash()
{
	tot=n;
	int m=n;
	ll pow1=1,pow2=1;
	for (int k=1;k<=maxk;++k)
	{
		while(len[a[m]]<k)m--;
		for(int j=1;j<=m;++j)
		{
			int i=a[j],x=s[i][k-1]-'a'+1,y=s[i][len[i]-k]-'a'+1;
			pre1[i]=(pre1[i]*b1+x)%mod1;
			pre2[i]=(pre2[i]*b2+x)%mod2;
			suf1[i]=(suf1[i]+pow1*y)%mod1;
			suf2[i]=(suf2[i]+pow2*y)%mod2;
			int t=findpre(pre1[i],pre2[i]);
			if(!t)
			{
				int p=pre1[i]%H;
				ne[i]=h[p];
				h[p]=i;
				id[i]=i;
				same[i]=0;
			}
			else
			{
				same[i]=same[t];
				same[t]=i;
			}
		}
		
		int c=0;
		for(int j=1;j<=m;++j)
		{
			int i=a[j],t=findpre(suf1[i],suf2[i]);
			if(!t)continue;
			if(!sh[t])tmp[++c]=t;
			sn[i]=sh[t];
			sh[t]=i;
		}
		for(int j=1;j<=c;++j)
		{
			int t=tmp[j];
			int u=group(sh[t],1),v=group(t,0);
			if(u!=v)save(u,v);
			sh[t]=0;
		}
		pos[k]=cnt;
		pow1=pow1*b1%mod1;
		pow2=pow2*b2%mod2;
		for(int j=1;j<=m;++j)
		{
			int i=a[j];;
			h[pre1[i]%H]=0;
		}
	}
	for(int i=1;i<=n;++i)
	{
		if(bel[1][i])save(i,bel[1][i]);
		if(bel[0][i])save(bel[0][i],i);
	}
	pos[maxk]=cnt;
	return;
}
void push(int u)
{
	if(vis[u])return;
	vis[u]=true;
	q[++r]=u;
	if(u<=n)++num;
	return;
}
void add(int i)
{
	int u=e[i].u,v=e[i].v;
	if(vis[v])return;
	if(vis[u])
	{
		push(v);
		return;
	}
	e[i].nxt=head[u];
	head[u]=i;
	return;
}
void bfs()
{
	while(l<=r)
	{
		int u=q[l++];
		for(int i=head[u];i;i=e[i].nxt)push(e[i].v);
	}
}
int solve()
{
	for(int i=1;i<=tot;++i)
	{
		head[i]=0;
		vis[i]=false;
	}
	l=1;
	r=num=0;
	push(1);
	for(int k=maxk;k>=1;--k)
	{
		for(int i=pos[k-1]+1;i<=pos[k];++i)add(i);
		bfs();
		if(num==n)return k;
	}
	return 0;
}
int main()
{
	ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;++i){
    	cin>>s[i];
    	len[i]=s[i].size();
    	a[i]=i;
	}
	if(n==1)
	{
		cout<<len[1]<<"\n";
		return 0;
	}
	sort(a+1,a+1+n,cmp);
	maxk=len[a[2]];
	srand(time(0));
	b1=257+rand()%900000000;
	b2=257+rand()%900000000;
	
	for(int i=1;i<=n;i++)ss[i]=s[a[i]];
	for(int i=1;i<=n;i++)
	{
		s[i].swap(ss[i]);
		len[i]=s[i].size();
		a[i]=i;
	}
	buildhash();
	
	int ans1=solve();
	if(!ans1)
	{
		cout<<0;
		return 0;
	}
	for(int i=1;i<=cnt;++i)swap(e[i].u,e[i].v);
	int ans2=solve();
	cout<<min(ans1,ans2);
    return 0;
}