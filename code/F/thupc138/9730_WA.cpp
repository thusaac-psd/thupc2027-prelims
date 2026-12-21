#include<bits/stdc++.h>
#define int long long
using namespace std;
int read()
{
	int x=0,fl=1;
	char c=getchar();
	while (c!='-'&&(c<'0'||c>'9')) c=getchar();
	if (c=='-')
	{
		fl=-1;
		c=getchar();
	}
	while (c>='0'&&c<='9')
	{
		x=x*10+c-'0';
		c=getchar();
	}
	return x*fl;
}
int T,n,a[200005],mn,s,top;
int u[66][66],r[66][66];
int as[66][66];
int pr[66][66],st[66];
vector<int> mb[66][66];
int m;
pair<int,int> b[200005];
int v3(int v,int le)
{
	while (le)
	{
		v=(v+2)/3;
		le--;
	}
	return v;
}
int v2(int v,int le)
{
	while (le)
	{
		v=(v+1)/2;
		le--;
	}
	return v;
}
bool dt(int x,int y)
{
	while (top&&as[x][y])
	{
		if (pr[x][y])
		{
			int v=min(as[x][y],pr[x][y]);
			pr[x][y]-=v;
			as[x][y]-=v;
			if (pr[x][y]==0) top--;
		}
		if (top&&as[x][y]);
		else break;
//		cout<<x<<' '<<y<<":"<<top<<","<<st[top]<<endl;
		int v=min(pr[x][st[top]],v3(as[x][y],st[top]-y)),wh=st[top];
		pr[x][wh]-=v;
		m+=v;
		u[x][wh-1]+=v;
		pr[x][wh-1]+=v*3;
		if (pr[x][wh]==0) top--;
		if (pr[x][wh-1]) st[++top]=wh-1;
		
	}
	if (as[x][y]) return 1;
	return 0;
}
signed main()
{
	T=read();
	while (T--)
	{
		s=0;
		n=read();
		m=0;
		memset(u,0,sizeof(u));
		memset(r,0,sizeof(r));
		memset(as,0,sizeof(as));
		memset(pr,0,sizeof(pr));
		for (int i=1;i<=n;i++)
		{
			a[i]=read();
			s+=a[i];
		}
		mn=a[n];
		for (int i=1;i<n;i++) mn=min(mn,a[i]);
		bool fl=0;
		a[++n]=s;
		int mxr=0,mxc=0;
		for (int i=1;i<=n;i++)
		{
			if (a[i]%mn)
			{
				fl=1;
				break;
			}
			a[i]/=mn;
			s+=a[i];
			b[i].first=b[i].second=0;
			while (a[i]%2==0)
			{
				a[i]/=2;
				b[i].first++;
			}
			while (a[i]%3==0)
			{
				a[i]/=3;
				b[i].second++;
			}
			if (a[i]!=1)
			{
				fl=1;
				break;
			}
		}
		if (fl==1)
		{
			printf("No\n");
			continue;
		}
		mxr=b[n].first,mxc=b[n].second;
		n--;
		int cntr=0,cntc=0;
		for (int i=0;i<66;i++) for (int j=0;j<66;j++) mb[i][j].clear();
		for (int i=1;i<=n;i++) mb[b[i].first][b[i].second].push_back(i);
		for (int i=1;i<=n;i++)
		{
			if (mxc<b[i].second) fl=1;
			if (mxr<b[i].first) fl=1;
			if (fl==1) break;
			if (mxc==b[i].second) cntc=1;
			if (mxr==b[i].first) cntr=1;
		}
		if (fl==1||(cntc+cntr>1))
		{
			printf("No\n");
			continue;
		}
		pr[mxr][mxc]=1;
		for (int i=1;i<=n;i++)
		{
			as[b[i].first][b[i].second]++;
		}
		for (int i=mxr;i>=0;i--)
		{
			top=0;
			if (fl==1) break;
			for (int j=mxc;j>=0;j--)
			{
				if (pr[i][j]) st[++top]=j;
				if (as[i][j])
				{
					fl=dt(i,j);
					if (fl==1) break;
				}
			}
			if (!i) break;
			for (int j=mxc;j>=0;j--)
			{
				if (!pr[i][j]) continue;
				pr[i-1][j]+=pr[i][j]*2;
				m+=pr[i][j];
				r[i-1][j]+=pr[i][j];
				pr[i][j]=0;
			}
		}
		for (int i=mxr;i>=0;i--)
		{
			for (int j=mxc;j>=0;j--) if (pr[i][j]||as[i][j]) fl=1;
		}
		if (fl==1)
		{
			printf("No\n");
			continue;
		}
		printf("Yes\n%lld\n",m);
		for (int i=0;i<=mxr;i++)
		{
			for (int j=0;j<=mxc;j++)
			{
				while (u[i][j]--)
				{
					int x=mb[i][j].back(),y=x;
					printf("3 %lld",x);
					mb[i][j].pop_back();
					x=mb[i][j].back();
					y=min(x,y);
					printf(" %lld",x);
					mb[i][j].pop_back();
					x=mb[i][j].back();
					y=min(x,y);
					printf(" %lld\n",x);
					mb[i][j].pop_back();
					mb[i][j+1].push_back(y);
				}
				while (r[i][j]--)
				{
					int x=mb[i][j].back(),y=x;
					printf("2 %lld",x);
					mb[i][j].pop_back();
					x=mb[i][j].back();
					y=min(x,y);
					printf(" %lld\n",x);
					mb[i][j].pop_back();
					mb[i+1][j].push_back(y);
				}
			}
		}
	}
	return 0;
}