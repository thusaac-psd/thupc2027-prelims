#include<bits/stdc++.h>
using namespace std;
template <typename T>inline void read(T &x)
{
    x=0;char c=getchar();bool f=0;
    for(;c<'0'||c>'9';c=getchar())f|=(c=='-');
    for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c-'0');
    x=(f?-x:x);
}
const int N = 2e5+7;
int n;
typedef long long LL;
const int M = 80;
LL a[N];
vector<int> id[100][100];
LL t=0;
void div(LL x,LL &i,LL &j)
{
	i=j=0;
	while(x%2==0)x/=2,i++;
	while(x%3==0)x/=3,j++;
	if(t==0)
	{
		t=x;
	}
	else if(t==-1)
	{
		t=-1;
	}
	else if(t!=x)
	{
		t=-1;
	}
	else t=x;
}
LL ret[M],row[M][M],line[M][M];
struct node
{
	int k,a,b,c;
};
int get(vector<int> &v)
{
	int x=v.back();
	v.pop_back();
	return x;
} 
void solve()
{
	read(n);
	t=0;
	for(int i=0;i<=70;i++)
	for(int j=0;j<=70;j++)
	{
		id[i][j].clear();
		ret[i]=0;
		row[i][j]=line[i][j]=0;
	}
	LL S=0;
	LL R=0,C=0;
	for(int i=1;i<=n;i++)
	{
		read(a[i]);
		S+=a[i];
	}
	div(S,R,C);
	for(int i=1;i<=n;i++)
	{
		LL x=0,y=0;;
		div(a[i],x,y);
		if(x>R||y>C)
		{
			printf("No\n");
			return;
		}
		id[x][y].push_back(i);
	}
	if(t==-1)
	{
		printf("No\n");
		return;
	}
	ret[C]=1;
	for(int i=R;i>=1;i--)
	{
		for(int j=0;j<C;j++)
		{
			LL c=id[i][j].size();
			LL nd=c+row[i][j]-ret[j];
			row[i][j+1]=max(0ll,nd+2)/3;
		}
		for(int j=0;j<=C;j++)
		{
			LL c=id[i][j].size();
			line[i][j]=ret[j]+3*row[i][j+1]-c-row[i][j];
			if(line[i][j]<0)
			{
				printf("No\n");
				return;
			}
			ret[j]=2*line[i][j];
		}
	}
	for(int j=C;j>=0;j--)
	{
		LL c=id[0][j].size();
		row[0][j]=ret[j]+3*row[0][j+1]-c;
		if(row[0][j]<0)
		{
			printf("No\n");
			return;
		}
	}
	if(row[0][0]!=0)
	{
		printf("No\n");
		return;
	}
	vector<node> op;
	for(int x=0;x<=R;x++)
	for(int y=0;y<=C;y++)
	{
		if(x<R)
		{
			for(int i=0;i<line[x+1][y];i++)
			{
				int u=get(id[x][y]);
				int v=get(id[x][y]);
				op.push_back({2,u,v,0});
				id[x+1][y].push_back(min(u,v));
			}
		}
		if(y<C)
		{
			for(int i=0;i<row[x][y+1];i++)
			{
				int u=get(id[x][y]);
				int v=get(id[x][y]);
				int w=get(id[x][y]);
				op.push_back({3,u,v,w});
				id[x][y+1].push_back(min({u,v,w}));
			}
		}
	}
	printf("Yes\n");
	printf("%d\n",(int)op.size());
	for(auto u:op)
	{
		if(u.k==2)printf("%d %d %d\n",2,u.a,u.b);
		else printf("%d %d %d %d\n",3,u.a,u.b,u.c);
	}
}
int main()
{
	int t;
	read(t);
	while(t--)
	{
		solve();
	}
    return 0;
}
