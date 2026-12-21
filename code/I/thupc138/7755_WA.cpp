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
int T;
int xa,xb,xc,ya,yb,yc;
int xaa,xbb,xcc,yaa,ybb,ycc;
int A[3];
int AA[18];
int n;
struct f{
	int a[18];
	int id;
} a[18];
void ck()
{
	n=3;
	a[0].a[0]=a[0].a[1]=a[0].a[2]=1;
	a[0].a[3]=3;
	a[1].a[0]=xa,a[1].a[1]=xb,a[1].a[2]=xc;
	a[1].a[3]=xaa+xbb+xcc;
	a[2].a[0]=ya,a[2].a[1]=yb,a[2].a[2]=yc;
	a[2].a[3]=yaa+ybb+ycc;
	for (int j=0;j<n;j++)
	{
		a[j].id=j;
		A[j]=0;
//		for (int k=0;k<=n;k++) cout<<a[j].a[k]<<' ';
//		cout<<endl;
	}
	for (int j=0;j<n;j++)
	{
		int t=j;
		while (a[t].a[j]==0&&t<n) t++;
		if (t==n)
		{
			printf("No\n");
			return;
		}
		if (t!=j) swap(a[t],a[j]);
		for (int i=0;i<n;i++)
		{
			if (i==j) continue;
			int tt=a[i].a[j];
			for (int k=0;k<=n;k++) a[i].a[k]=a[i].a[k]*a[j].a[j]-a[j].a[k]*tt;
//			cout<<j<<' '<<i<<":"<<a[i].a[j]<<" "<<a[j].a[j]<<endl;
//			for (int k=0;k<=n;k++) cout<<a[j].a[k]<<' ';
//			cout<<endl;
		}
	}
	for (int j=0;j<n;j++)
	{
		if (a[j].a[j]==0||a[j].a[n]%a[j].a[j])
		{
			printf("No\n");
			return;
		}
		A[j]=a[j].a[n]/a[j].a[j];
	}
//	cout<<A[0]<<' '<<A[1]<<' '<<A[2]<<endl;
	n=9;
	int nW=12;
	for (int j=0;j<nW;j++)
	{
		memset(a[j].a,0,sizeof(a[j].a));
		a[j].id=j;
		AA[j]=0;
	}
	a[0].a[0]=a[0].a[1]=a[0].a[2]=1;
	a[0].a[9]=A[0];
	a[1].a[3]=a[1].a[4]=a[1].a[5]=1;
	a[1].a[9]=A[1];
	a[2].a[6]=a[2].a[7]=a[2].a[8]=1;
	a[2].a[9]=A[2];
	a[3].a[0]=xa,a[3].a[3]=xb,a[3].a[6]=xc;
	a[3].a[9]=xaa;
	a[4].a[1]=xa,a[4].a[4]=xb,a[4].a[7]=xc;
	a[4].a[9]=xbb;
	a[5].a[2]=xa,a[5].a[5]=xb,a[5].a[8]=xc;
	a[5].a[9]=xcc;
	a[6].a[0]=1,a[6].a[3]=1,a[6].a[6]=1;
	a[6].a[9]=1;
	a[7].a[1]=1,a[7].a[4]=1,a[7].a[7]=1;
	a[7].a[9]=1;
	a[8].a[2]=1,a[8].a[5]=1,a[8].a[8]=1;
	a[8].a[9]=1;
	a[9].a[0]=ya,a[9].a[3]=yb,a[9].a[6]=yc;
	a[9].a[9]=yaa;
	a[10].a[1]=ya,a[10].a[4]=yb,a[10].a[7]=yc;
	a[10].a[9]=ybb;
	a[11].a[2]=ya,a[11].a[5]=yb,a[11].a[8]=yc;
	a[11].a[9]=ycc;
	for (int j=0;j<nW;j++)
	{
		a[j].id=j;
//		for (int k=0;k<=n;k++) cout<<a[j].a[k]<<' ';
//		cout<<endl;
	}
	for (int j=0;j<n;j++)
	{
		int t=j;
		while (a[t].a[j]==0&&t<nW) t++;
		if (t==nW)
		{
			printf("No\n");
			return;
		}
		swap(a[t],a[j]);
		for (int i=0;i<nW;i++)
		{
			if (i==j) continue;
			int tt=a[i].a[j];
			for (int k=0;k<=n;k++) a[i].a[k]=a[i].a[k]*a[j].a[j]-a[j].a[k]*tt;
		}
	}
	for (int j=0;j<nW;j++)
	{
		a[j].id=j;
//		for (int k=0;k<=n;k++) cout<<a[j].a[k]<<' ';
//		cout<<endl;
	}
	for (int j=0;j<n;j++)
	{
		if ((a[j].a[j]==0&&a[j].a[n])||a[j].a[n]%a[j].a[j])
		{
			printf("No\n");
			return;
		}
		AA[j]=a[j].a[n]/a[j].a[j];
	}
//	for (int i=0;i<n;i++) cout<<AA[i]<<' ';
//	cout<<endl;
	for (int j=0;j<3;j++)
	{
		if (AA[j]+AA[j+3]+AA[j+6]!=1)
		{
			printf("No\n");
			return;
		}
		if (AA[j]*AA[j]+AA[j+3]*AA[j+3]+AA[j+6]*AA[j+6]==1)
		{
			if (j==0&&AA[0]==0)
			{
				printf("No\n");
				return;
			}
			if (j==1&&AA[4]==0)
			{
				printf("No\n");
				return;
			}
			if (j==2&&AA[8]==0)
			{
				printf("No\n");
				return;
			}
		}
	}
	printf("Yes\n");
	return;
}
signed main()
{
	T=read();
	while (T--)
	{
		xa=read(),ya=read(),xb=read(),yb=read(),xc=read(),yc=read();
		xaa=read(),yaa=read(),xbb=read(),ybb=read(),xcc=read(),ycc=read();
		ck();
	}
	return 0;
}