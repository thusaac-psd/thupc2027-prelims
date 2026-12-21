#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
const int N=400000;
char s[N],t[N];
int k,ans[N],p[N],q[N];
void work(int x)
{
	ans[k++]=x;
}
int main()
{
	int T,n,l,r,i,cnt0,cnt1;
	for (scanf("%d",&T);T;T--)
	{
		scanf("%d%s",&n,s+1);
		l=r=k=0;
		for (i=1;i<n-1;i++) if (!l&&s[i]==s[i+1]&&s[i]==s[i+2])
		{
			l=i;
			r=i+2;
			if (s[i]=='1') work(i+1);
		}
		if (!l&&s[1]=='1'&&s[2]=='1')
		{
			l=1;
			r=3;
			work(1);
		}
		if (!l&&s[n]=='1'&&s[n-1]=='1')
		{
			l=n-2;
			r=n;
			work(n);
		}
		if (!l&&s[1]=='0'&&s[2]=='0')
		{
			s[1]=s[2]='1';
			work(1);
			if (n==3)
			{
				l=1;
				r=3;
				work(2);
			}
			else
			{
				for (i=1;s[i]=='1';i++);
				l=i-3;
				r=i;
				work(i-2);
			}
		}
		if (!l&&s[n]=='0'&&s[n-1]=='0')
		{
			s[n]=s[n-1]='1';
			work(n);
			if (n==3)
			{
				l=1;
				r=3;
				work(2);
			}
			else
			{
				for (i=n;s[i]=='1';i--);
				l=i;
				r=i+3;
				work(i+2);
			}
		}
		if (!l)
		{
			printf("-1\n");
			continue;
		}
		cnt0=cnt1=0;
		for (i=1;i<l;i++) if (s[i]=='1') p[++cnt0]=i;
		for (i=n;i>r;i--) if (s[i]=='1') q[++cnt1]=i;
		while (cnt0||cnt1)
		{
			if (!cnt0)
			{
				if (cnt1==1||q[cnt1-1]-q[cnt1]>1)
				{
					work(q[cnt1]-2);
					work(q[cnt1--]-1);
					continue;
				}
				if (cnt1>2&&q[cnt1-2]-q[cnt1-1]==1)
				{
					work(q[cnt1]+1);
					cnt1-=3;
					continue;
				}
				work(2);
				work(1);
				work(q[cnt1]);
				cnt1-=2;
				continue;
			}
			if (!cnt1)
			{
				if (cnt0==1||p[cnt0]-p[cnt0-1]>1)
				{
					work(p[cnt0]+2);
					work(p[cnt0--]+1);
					continue;
				}
				if (cnt0>2&&p[cnt0-1]-p[cnt0-2]==1)
				{
					work(p[cnt0]-1);
					cnt0-=3;
					continue;
				}
				work(n-1);
				work(n);
				work(p[cnt0]);
				cnt0-=2;
				continue;
			}
			if (cnt0>1&&p[cnt0]-p[cnt0-1]==1)
			{
				work(q[cnt1]-2);
				work(p[cnt0]);
				cnt0-=2;
				work(q[cnt1--]-1);
				continue;
			}
			if (cnt1>1&&q[cnt1-1]-q[cnt1]==1)
			{
				work(p[cnt0]+2);
				work(q[cnt1]);
				cnt1-=2;
				work(p[cnt0--]+1);
				continue;
			}
			if (p[cnt0]==1)
			{
				cnt0--;
				work(q[cnt1]-2);
				work(1);
				work(q[cnt1--]-1);
				continue;
			}
			if (q[cnt1]==n)
			{
				cnt1--;
				work(p[cnt0]+2);
				work(n);
				work(p[cnt0--]+1);
				continue;
			}
			if (cnt0==1&&cnt1==1)
			{
				work(p[cnt0]+2);
				work(p[cnt0--]+1);
				work(2);
				work(1);
				work(q[cnt1--]-1);
				continue;
			}
			if (cnt0>1)
			{
				work(p[cnt0]+2);
				work(p[cnt0--]+1);
				q[cnt1+1]=q[cnt1]-1;
				cnt1++;
				continue;
			}
			work(q[cnt1]-2);
			work(q[cnt1--]-1);
			p[cnt0+1]=p[cnt0]+1;
			cnt0++;
		}
		printf("%d\n",k);
		for (i=k-1;i>=0;i--) printf("%d ",ans[i]);
		printf("\n");
//		int x,j;
//		for (i=1;i<=n;i++) t[i]='0';
//		for (i=k-1;i>=0;i--)
//		{
//			x=ans[i];
//			for (j=x-1;j&&t[j]!=t[x];j--);
//			if (j) t[j]^=1;
//			for (j=x+1;j<=n&&t[j]!=t[x];j++);
//			if (j<=n) t[j]^=1;
//			t[x]^=1;
//		}
//		for (i=1;i<=n&&s[i]==t[i];i++);
//		if (i<=n) return -1;
	}
	return 0;
}