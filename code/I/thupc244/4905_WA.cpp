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
const int inf=2e18;
pii nope={inf,inf};
pii getxy(int x1,int y1,int x2,int y2,int ff)
{
	int a=x1,b=x2,c=rd();
	int d=y1,e=y2,f=rd();
	if((b*d-a*e)==0)return nope;//nooo
	if((c*d-a*f)%(b*d-a*e))return nope;
	if((c*e-b*f)%(a*e-b*d))return nope;
	pii res={(c*e-b*f)/(a*e-b*d),(c*d-a*f)/(b*d-a*e)};
	if((res.a+res.b*2)%3!=ff)return nope;
	return res;
}
signed main()
{
	ios::sync_with_stdio(false);
	cout.tie(0);
	int T=1;
	T=rd();
	while(T--)
	{
		int A=rd(),B=rd();
		int x1=rd()-A,y1=rd()-B,x2=rd()-A,y2=rd()-B;
		pii P=getxy(x1,y1,x2,y2,0);
		pii Q=getxy(x1,y1,x2,y2,1);
		pii R=getxy(x1,y1,x2,y2,2);
		if(P==nope||Q==nope||R==nope){cout<<"No"<<'\n';continue;}
		pii p[3]={P,Q,R};
		sort(p,p+3);
		int a1=p[1].a-p[0].a,b1=p[1].b-p[0].b;
		int a2=p[2].a-p[0].a,b2=p[2].b-p[0].b;
		vector<int>v={a1,b1,a2,b2};
		if(v==(vector<int>){1,-1,1,0}||v==(vector<int>){0,1,1,0}||v==(vector<int>){0,1,1,1}||v==(vector<int>){1,0,1,1})cout<<"Yes\n";
		else cout<<"No\n";
	}
}
