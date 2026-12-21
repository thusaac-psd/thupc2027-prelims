#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef vector<int> vi;
#define mp make_pair
#define pb push_back
#define fi first
#define se second
inline int read()
{
	int x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+(c^48);c=getchar();}
	return x*f;
}
const int N=1.5e5+10,M=3.1e7;
string s[N];
const int b1=19260817,m1=998244853;
const int b2=998244353,m2=1e9+9;
struct node{
	int len;
	int h1,h2;
	bool operator<(const node&x)const
	{
		if(len!=x.len)return len>x.len;
		return h1!=x.h1?h1<x.h1:h2<x.h2;
	}
	bool operator==(const node&x)const{return len==x.len&&h1==x.h1&&h2==x.h2;}
}a[N<<1];
int n,m,mid;
int getid(const node &x)
{
	int i=lower_bound(a+1,a+m+1,x)-a;
	return i+n;
}
int head[M],edge[M],nxt[M],ver[M],tot=0;
void add(int x,int y)
{
//	printf("add(%d, %d)\n",x,y);
	ver[++tot]=y;
	nxt[tot]=head[x];
	head[x]=tot;
}
int low[N],dfn[N],st[N],top=0,cnt=0,num=0,col[N];bool vis[N];
void init()
{
	num=cnt=top=0;
	for(int i=1;i<=n+m;i++)low[i]=dfn[i]=col[i]=0;
}
void tarjan(int x)
{
	dfn[x]=low[x]=++num;
	st[++top]=x;
	vis[x]=1;
	for(int i=head[x];i;i=nxt[i])
	{
		int y=ver[i];
		if(y>n&&a[y-n].len<mid)continue;
		if(!dfn[y])
		{
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}
		else if(vis[y])low[x]=min(low[x],dfn[y]);
	}
	if(dfn[x]==low[x])
	{
		cnt++;
		int y=0;
		do{
			y=st[top--];
			vis[y]=0;
			col[y]=cnt;
		}while(x!=y);
	}
}
bool check()
{
	init();
	for(int i=1;i<=n;i++)if(!dfn[i])tarjan(i);
	for(int i=n+1;i<=n+m;i++)if(!dfn[i]&&a[i].len>=mid)tarjan(i);
	for(int i=2;i<=n;i++)if(col[i]!=col[1])return false;
	return true;
}
int main()
{
	ios::sync_with_stdio(false);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>s[i];
//	a[++m]=node{0,0,0};
	for(int i=1;i<=n;i++)
	{
		int k=s[i].length();
		int x1=0,x2=0;
		for(int j=0;j<k;j++)
		{
			x1=(1ll*x1*b1+s[i][j])%m1;
			x2=(1ll*x2*b2+s[i][j])%m2;
			a[++m]=node{j+1,x1,x2};
		}
		x1=0,x2=0;
		int mul1=1,mul2=1;
		for(int j=k-1;j>=0;j--)
		{
			x1=(x1+1ll*mul1*s[i][j])%m1;
			x2=(x2+1ll*mul2*s[i][j])%m2;
			mul1=1ll*mul1*b1%m1;
			mul2=1ll*mul2*b2%m2;
			a[++m]=node{k-j,x1,x2};
		}
	}
	sort(a+1,a+m+1);
//	printf("m=%d\n",m);
	m=unique(a+1,a+m+1)-a-1;
//	printf("m=%d\n",m);
//	for(int i=1;i<=m;i++)printf("len=%d, hash=(%d,%d)\n",a[i].len,a[i].h1,a[i].h2);
	for(int i=1;i<=n;i++)
	{
		int k=s[i].length();
		int x1=0,x2=0;
		for(int j=0;j<k;j++)
		{
			x1=(1ll*x1*b1+s[i][j])%m1;
			x2=(1ll*x2*b2+s[i][j])%m2;
			node tmp=node{j+1,x1,x2};
			int id=getid(tmp);
//			if(j+1!=2)continue;
//			printf("len=%d, hash=(%d, %d)\n",tmp.len,tmp.h1,tmp.h2);
			add(id,i);
		}
		x1=0,x2=0;
		int mul1=1,mul2=1;
		for(int j=k-1;j>=0;j--)
		{
			x1=(x1+1ll*mul1*s[i][j])%m1;
			x2=(x2+1ll*mul2*s[i][j])%m2;
			mul1=1ll*mul1*b1%m1;
			mul2=1ll*mul2*b2%m2;
			node tmp=node{k-j,x1,x2};
			int id=getid(tmp);
//			if(k-j!=2)continue;
			add(i,id);
		}
	}
//	mid=2;
//	printf("%d\n",check());
//	return 0;
	int L=1,R=1.5e7,ans=0;
	while(L<=R)
	{
		mid=(L+R)>>1;
		if(check())ans=mid,L=mid+1;
		else R=mid-1; 
	}
	printf("%d\n",ans);
	return 0;
}