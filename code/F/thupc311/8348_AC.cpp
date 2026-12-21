#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2e5+10;
int T,n;
ll a[N],sum;
struct node{
	int x,y;
}b[N];
int m3,m2;
ll p[100][100],v[100][100],u[100][100],l[100][100],e2[61],e3[40];
vector<int>id[100][100],tmp;
vector<vector<int>>ans;
int print(int a,int b,int c)
{
	if(a>b)swap(a,b);
	if(b>c)swap(b,c);
	if(a>b)swap(a,b);
	tmp.clear();
	tmp.push_back(3);
	tmp.push_back(a);
	tmp.push_back(b);
	tmp.push_back(c);
	ans.push_back(tmp);
	return a;
}
int print(int a,int b)
{
	if(a>b)swap(a,b);
	tmp.clear();
	tmp.push_back(2);
	tmp.push_back(a);
	tmp.push_back(b);
	ans.push_back(tmp);
	return a;
}
bool check(int i)
{
	if(sum%a[i])return true;
	ll v=sum/a[i];
	while(v%2==0)
	{
		b[i].x++;
		v/=2;
	}
	while(v%3==0)
	{
		b[i].y++;
		v/=3;
	}
	m2=max(m2,b[i].x);
	m3=max(m3,b[i].y);
	return v!=1;
}
void solve()
{
	ans.clear();
	sum=m2=m3=0;
	scanf("%d",&n);
	for(int i=1;i<=n;i++)b[i].x=b[i].y=0; 
	for(int i=1;i<=n;i++)scanf("%lld",&a[i]),sum+=a[i];

	for(int i=1;i<=n;i++)
		if(check(i))
		{
			puts("NO");
			return;
		}
	for(int i=0;i<=m2+1;i++)
		for(int j=0;j<=m3+1;j++)
		{
			p[i][j]=v[i][j]=u[i][j]=l[i][j]=0;
			id[i][j].clear();
		}
	
	for(int i=1;i<=n;i++)
		v[b[i].x][b[i].y]++,id[b[i].x][b[i].y].push_back(i);
//	for(int i=0;i<=m2;i++)
//	{
//		for(int j=0;j<=m3;j++)
//			printf("%lld ",v[i][j]);
//		puts("");
//	}
	p[0][0]++;
//	puts("---------");
//	for(int i=0;i<=20;i++)printf("%lld ",e3[i]);
//	puts("----");
	for(int i=0;i<=m2;i++)
	{
		for(int j=m3;j>=0;j--)
		{
//			printf("@@@@ %d %d\n",i,j);
//			for(int i=0;i<=m2;i++)
//			{
//				for(int j=0;j<=m3;j++)
//					printf("%lld ",p[i][j]);
//				puts("");
//			}
			if(p[i][j]<v[i][j])
			{
				int fg=0;
				long long dlt=(v[i][j]-p[i][j])*e3[m3-j],sum=0;
//				printf("%d %lld\n",m3-j,v[i][j]-p[i][j]);
				for(int k=j-1;k>=0;k--)
				{
//					printf("!!%lld %lld\n",dlt,sum+p[i][k]*e3[m3-k]);
					if(sum+p[i][k]*e3[m3-k]>=dlt)
					{
						
						fg=1;
						long long cnt=(dlt-sum+e3[m3-k]-1)/e3[m3-k];
						p[i][k]-=cnt;
						sum-=p[i][k+1]*e3[m3-k-1];
						l[i][k+1]+=cnt;
						p[i][k+1]+=cnt*3;
						for(int z=k+1;z<j;z++)
						{
							cnt=(dlt-sum+e3[m3-z]-1)/e3[m3-z];
							p[i][z]-=cnt;
							sum-=p[i][z+1]*e3[m3-z-1];
							l[i][z+1]+=cnt;
							p[i][z+1]+=cnt*3;
						}
						break;
					}
					sum+=p[i][k]*e3[m3-k];
				}
				if(fg==0)
				{
//					printf("%d %d\n",i,j);
					puts("NO");
					return;
				}
			}
		}
		for(int j=0;j<=m3;j++)
		{
			if(p[i][j]>v[i][j])
			{
				u[i+1][j]+=p[i][j]-v[i][j];
				p[i+1][j]+=(p[i][j]-v[i][j])*2;
				p[i][j]=v[i][j];
			}
		}
	}
	for(int j=0;j<=m3;j++)
		if(u[m2+1][j])
		{
			puts("NO");
			return;
		}
	for(int i=m2;i>=0;i--)
		for(int j=m3;j>=0;j--)
		{
			int p=0,sz=id[i][j].size();
			while(u[i][j])
			{
				u[i][j]--;
				int mn=print(id[i][j][p],id[i][j][p+1]);
				id[i-1][j].push_back(mn);
				p+=2;
			}
			while(l[i][j])
			{
				l[i][j]--;
				int mn=print(id[i][j][p],id[i][j][p+1],id[i][j][p+2]);
				id[i][j-1].push_back(mn);
				p+=3;
			}
		}
	puts("Yes");
	printf("%d\n",(int)ans.size());
	for(int i=0;i<(int)ans.size();i++)
	{
		for(int v:ans[i])printf("%d ",v);
		puts("");
	}
	return;
}
int main()
{
	e2[0]=1;
	e3[0]=1;
	for(int i=1;i<=60;i++)e2[i]=e2[i-1]*2;
	
	for(int i=1;i<=38;i++)e3[i]=e3[i-1]*3;
	
//	for(int i=0;i<=10;i++)printf("%d") 
	
	scanf("%d",&T);
	while(T--)
	{
		solve();
	}
	return 0;
}