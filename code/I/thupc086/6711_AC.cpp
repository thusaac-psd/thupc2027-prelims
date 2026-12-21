#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
#define vi vector<int>
#define pb emplace_back
#define reset(a,x) memset(a,x,sizeof(a))
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
const string file_name="";
void fileIO()
{
	freopen((file_name+".in").c_str(),"r",stdin);
	freopen((file_name+".out").c_str(),"w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
}
const int N=2e5+10,P=998244353,inf=1e18;
bool check(int a1,int a2,int b1,int b2,int c1,int c2)
{
	int x=a1*b2-a2*b1;
	if(x!=0)
	{
		int dx=c1*b2-c2*b1,dy=a1*c2-a2*c1;
		if(dx%x==0&&dy%x==0)return 1;
		return 0;
	}
	int x1=0,x2=0,p1=0,d=__gcd(a1,b1);
	if(d!=0)
	{
		x1=a1/d,x2=b1/d,p1=d;
		if(x1<0||(x1==0&&x2<0))x1=-x1,x2=-x2,p1=-p1;
	}
	int y1=0,y2=0,p2=0;d=__gcd(a2,b2);
	if(d!=0)
	{
		y1=a2/d,y2=b2/d,p2=d;
		if(y1<0||(y1==0&&y2<0))y1=-y1,y2=-y2,p2=-p2;
	}
	int t1=0,t2=0;
	if(p1==0)
	{
		if(c1!=0)return 0;
		if(c1%p1!=0)return 0;
		t1=c1/p1;
	}
	if(p2==0)
	{
		if(c2!=0)return 0;
		if(c2%p2!=0)return 0;
		t2=c2/p2;
	}
	if(p1!=0&&p2!=0&&t1!=t2)return 0;
	return 1;
}
int dis(int x1,int y1,int x2,int y2)
{
	return (y2-y1)*(y2-y1)+(x2-x1)*(x2-x1);
}
void solve()
{
	int x1,y1,x2,y2,x3,y3;cin>>x1>>y1>>x2>>y2>>x3>>y3;
	int x4,y4,x5,y5,x6,y6;cin>>x4>>y4>>x5>>y5>>x6>>y6;
	if(!check(2*x2-x3-x1,2*y2-y3-y1,2*x3-x2-x1,2*y3-y2-y1,x4-x1,y4-y1))
	{
		cout<<"No"<<'\n';
		return;
	}
	if(!check(2*x1-x3-x2,2*y1-y3-y2,2*x3-x1-x2,2*y3-y1-y2,x5-x2,y5-y2))
	{
		cout<<"No"<<'\n';
		return;
	}
	if(!check(2*x1-x2-x3,2*y1-y2-y3,2*x2-x1-x3,2*y2-y1-y3,x6-x3,y6-y3))
	{
		cout<<"No"<<'\n';
		return;
	}
	vector<int>p2,p1;
	p1.push_back(dis(x1,y1,x2,y2));
	p1.push_back(dis(x1,y1,x3,y3));
	p1.push_back(dis(x3,y3,x2,y2));
	p2.push_back(dis(x4,y4,x5,y5));
	p2.push_back(dis(x4,y4,x6,y6));
	p2.push_back(dis(x6,y6,x5,y5));
	sort(p1.begin(),p1.end());
	sort(p2.begin(),p2.end());
	if(p1[0]!=p2[0]||p1[1]!=p2[1]||p1[2]!=p2[2])
		cout<<"No"<<'\n';
	else cout<<"Yes"<<'\n';
}
signed main()
{
//	fileIO();
	int id=0,t=1;cin>>t;
	while(t--)solve();
	return 0;
}
