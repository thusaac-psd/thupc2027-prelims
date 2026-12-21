#include<bits/stdc++.h>
using namespace std;
#define int long long
namespace IO
{
	char buf[1<<16],*p1=buf,*p2=buf,ibuf;
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,sizeof(buf),stdin)),p1==p2?EOF:*p1++)
	int rd(int x=0,int f=1)
	{
		for(;!isdigit(ibuf);ibuf=getchar())if(ibuf=='-')f=-1;
		for(;isdigit(ibuf);ibuf=getchar())x=x*10+(ibuf^48);
			return x*f;
	}
	int rds(char* s,int n=0)
	{
		for(;!isgraph(ibuf);ibuf=getchar())if(ibuf==EOF)return -1;
		for(;isgraph(ibuf);ibuf=getchar())s[n++]=ibuf;
			return s[n]=0,n;
	}
}using IO::rd;using IO::rds;
#define pii pair<int,int>
#define a first
#define b second
int a[200020];
vector<vector<int>>no={{-1}};
stack<int>v[66][66],__e;
int req[66];
int T(stack<int>&s)
{
	int res=s.top();s.pop();
	return res;
}
void sort3(int&x,int&y,int&z)
{
	if(x>y)swap(x,y);
	if(y>z)swap(y,z);
	if(x>y)swap(x,y);
}
void sort2(int&x,int&y)
{
	if(x>y)swap(x,y);
}
vector<vector<int>>slv(int N)
{
	int sum=0;for(int i=0;i<N;i++)sum+=a[i];
	int n=0,m=0;
	while(sum%2==0)sum/=2,n++;
	while(sum%3==0)sum/=3,m++;
	for(int i=0;i<N;i++)if(a[i]%sum)return no;
	for(int i=0;i<=n;i++)for(int j=0;j<=m;j++)v[i][j]=__e;
	for(int i=0;i<N;i++)
	{
		int x=a[i];int q=0,w=0;
		while(x%2==0)x/=2,q++;
		while(x%3==0)x/=3,w++;
		v[q][w].push(i+1);
	}
	vector<vector<int>>ans;
//	cerr<<"MAT: ";cerr<<endl;
//	for(int i=0;i<=n;i++,cerr<<endl)for(int j=0;j<=m;j++)
//	{
//		cerr<<v[i][j].size()<<' ';
//	}
//	cerr<<"MT"<<endl;
	for(int i=0;i<n;i++)
	{
		for(int j=0;j<=m+1;j++)req[j]=0;
		for(int j=m;j>=0;j--)
		{
			if((v[i][j].size()+req[j+1])&1)req[j]=1;
			else req[j]=0;
			int _m=req[j+1]*3-(int)v[i][j].size();
			if(req[j]<_m)req[j]=_m;
//			cerr<<"REQ: "<<i<<' '<<j<<' '<<req[j]<<endl;
		}
		if(req[0])return no;
		for(int j=0;j<=m;j++)
		{
			stack<int>&S=v[i][j];
			while(req[j+1]--)
			{
				if(S.size()<3)return no;
				int A=T(S),B=T(S),C=T(S);
				sort3(A,B,C);
				ans.push_back({3,A,B,C});
				v[i][j+1].push(A);
			}
			while(S.size())
			{
				int A=T(S),B=T(S);
				sort2(A,B);
				v[i+1][j].push(A);
				ans.push_back({2,A,B});
			}
		}
	}
	for(int j=0;j<m;j++)
	{
		int i=n;
		stack<int>&S=v[i][j];
		if(S.size()%3)return no;
		while(S.size())
		{
			int A=T(S),B=T(S),C=T(S);
			sort3(A,B,C);
			v[i][j+1].push(A);
			ans.push_back({3,A,B,C});
		}
	}
	return ans;
}
signed main()
{
//	ios::sync_with_stdio(false);
//	cout.tie(0);
	int T=1;
	T=rd();
	while(T--)
	{
		int n=rd();
		for(int i=0;i<n;i++)a[i]=rd();
		auto res=slv(n);
		if(res==no)cout<<"No"<<'\n';
		else
		{
			cout<<"Yes"<<'\n';
			cout<<res.size()<<'\n';
			for(auto v:res)
			{
				for(int x:v)cout<<x<<' ';
				cout<<'\n';
			}
		}
	}
}
