//Author: Kevin
#include<bits/stdc++.h>
//#pragma GCC optimize("O2")
using namespace std;
#define pb emplace_back
#define mp make_pair
#define ALL(x) (x).begin(),(x).end()
#define rALL(x) (x).rbegin(),(x).rend()
#define srt(x) sort(ALL(x))
#define rev(x) reverse(ALL(x))
#define rsrt(x) sort(rALL(x))
#define sz(x) (int)(x.size())
#define inf 0x3f3f3f3f
#define lb(v,x) (int)(lower_bound(ALL(v),x)-v.begin())
#define ub(v,x) (int)(upper_bound(ALL(v),x)-v.begin())
#define uni(v) v.resize(unique(ALL(v))-v.begin())
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
using i128=__int128_t;
void die(string S){puts(S.c_str());exit(0);}
struct p2
{
	ll x,y;
	p2(ll _x,ll _y):x(_x),y(_y){}
	p2(){}
	bool operator <(p2 p){return mp(x,y)<mp(p.x,p.y);}
	bool operator ==(p2 p){return x==p.x&&y==p.y;}
	bool operator !=(p2 p){return x!=p.x||y!=p.y;}
	p2 operator +(p2 p){return p2(x+p.x,y+p.y);}
	p2 operator -(p2 p){return p2(x-p.x,y-p.y);}
	ll operator *(p2 p){return x*p.x+y*p.y;}
	ll operator ^(p2 p){return x*p.y-y*p.x;}
	ll abs(){return x*x+y*y;}
};
inline int calc(const p2 &P)
{
	return ((P.x-P.y)%3+3)%3;
}
p2 split(p2 p,p2 dx,p2 dy,int &flag)
{
	ll A=p^dx;
	ll AA=dy^dx;
	ll B=p^dy;
	ll BB=dx^dy;
	if(A%AA||B%BB)
	{
		flag=0;
		return p2(0,0);
	}
	return p2(B/BB,A/AA);
}
int dist(p2 A,p2 B)
{
	p2 res=A-B;
	if(abs(res.x)>1) return 0;
	if(abs(res.y)>1) return 0;
	if(res.x&&res.x==res.y) return 0;
	return 1;
}
int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		p2 A,B,C,D,E,F;
		cin>>A.x>>A.y;
		cin>>B.x>>B.y;
		cin>>C.x>>C.y;
		cin>>D.x>>D.y;
		cin>>E.x>>E.y;
		cin>>F.x>>F.y;
		p2 dx=B-A;
		p2 dy=C-A;
		int flag=1;
		auto pr1=split(D-A,dx,dy,flag);
		auto pr2=split(E-A,dx,dy,flag);
		auto pr3=split(F-A,dx,dy,flag);
		if(flag)
		if(calc(pr1)==0)
		if(calc(pr2)==1)
		if(calc(pr3)==2)
		if(dist(pr1,pr2))
		if(dist(pr2,pr3))
		if(dist(pr1,pr3))
		{
			cout<<"Yes\n";
			continue;
		}
		cout<<"No\n";
	}
	return 0;
}