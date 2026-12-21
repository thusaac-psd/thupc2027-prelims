#include<bits/stdc++.h>
#define int long long 
using namespace std;
template<class T>inline void read(T&x)
{
	x=0;
	char c=getchar(),last=' ';
	while(!isdigit(c)) last=c,c=getchar();
	while(isdigit(c)) x=x*10+c-'0',c=getchar();
	if(last=='-') x=-x;
}
const int Q=60,M=50,N=2e5+5;
int T,n,S,tot;
int a[N];
int f[N],s[N][3];
__int128 w[Q][M];
int x1[5005],x2[5005],on;
vector<int> g[Q][M];
bool cmp(int p,int q)
{
	return w[p/M][p%M]<w[q/M][q%M];
}
signed main()
{
	for(int x=0;x<Q;x++)
	{
		__int128 p=1;
		for(int i=0;i<x;i++) 
			p*=2;
		for(int y=0;y<M;y++)
		{
			__int128 q=1;
			for(int i=0;i<y;i++) 
				q*=3;
			w[x][y]=p*q;
		}
	}
	vector<int> id;
	for(int x=0;x<Q;x++)
		for(int y=0;y<M;y++) 
			id.push_back(x*M+y);
	sort(id.begin(),id.end(),cmp);
	on=id.size();
	for(int i=0;i<on;i++) 
		x1[i]=id[i]/M,x2[i]=id[i]%M;
	read(T);
	while(T--)
	{
		read(n);
		S=0;
		for(int i=1;i<=n;i++) 
			read(a[i]),S+=a[i];
		int sc=S,X=0,Y=0;
		while(sc%2==0) sc/=2,X++;
		while(sc%3==0) sc/=3,Y++;
		for(int x=0;x<=X;x++)
			for(int y=0;y<=Y;y++) 
				g[x][y].clear();
		tot=0;
		int tot=1;
		int core=-1;
		for(int i=1;i<=n;i++)
		{
			int v=a[i],x=0,y=0;
			while(v%2==0) v/=2,x++;
			while(v%3==0) v/=3,y++;
			if(core<0) core=v;
			else if(core!=v) 
				tot=0;
//			if(x>X||y>Y) 
//				tot=0;
//			else 
				g[x][y].push_back(i);
		}
		if(sc!=core) 
			tot=0;
		int t1=0;
		for(int t=0;t<on&&tot;t++)
		{
			int x=x1[t],y=x2[t];
//			if(x>X||y>Y) continue;
			vector<int>&vec=g[x][y];
			int c=vec.size();
			if(c==0) 
				continue;
			if(x==X&&y==Y)
			{
				if(c==1) 
					t1=1;
				else 
					tot=0;
				continue;
			}
			int dmax=c/3;
			if((dmax&1)!=(c&1)) 
				dmax--;
			int d=-1;
			for(int q=dmax;q>=0;q-=2)
			{
				int p=(c-3*q)/2;
				if(p>0&&x>=X) 
					continue;
				if(q>0&&y>=Y) 
					continue;
				if(x<X&&!(x+1==X&&y==Y))
					if((int)g[x+1][y].size()+p==1) 	
						continue;
				if(y<Y&&!(x==X&&y+1==Y))
				{
					int late=(x>=1&&!g[x-1][y+1].empty());
					if(!late&&(int)g[x][y+1].size()+q==1) 
						continue;
				}
				d=q;
				break;
			}
			if(d<0)
			{
				tot=0;
				break;
			}
			int p=(c-3*d)/2;
			for(int k=1;k<=p;k++)
			{
				int i1=vec.back();
				vec.pop_back();
				int i2=vec.back();
				vec.pop_back();
//				if(i1>i2) 
//				swap(i1,i2);
				f[tot]=2;
				s[tot][0]=i1;
				s[tot][1]=i2;
				tot++;
				g[x+1][y].push_back(i1);
			}
			for(int k=1;k<=d;k++)
			{
				int i1=vec.back();
				vec.pop_back();
				int i2=vec.back();
				vec.pop_back();
				int i3=vec.back();
				vec.pop_back();
				f[tot]=3;
				s[tot][0]=i1;
				s[tot][1]=i2;
				s[tot][2]=i3;
				tot++;
				g[x][y+1].push_back(min(i1,min(i2,i3)));
			}
		}
		if(!tot||!t1)
		{
			puts("No");
			continue;
		}
		puts("Yes");
		printf("%lld\n",tot); 
		for(int i=0;i<tot;i++)
		{
			printf("%lld",f[i]);
			for(int j=0;j<f[i];j++) 
				printf(" %lld",s[i][j]);
			puts("");
		}
	}
}