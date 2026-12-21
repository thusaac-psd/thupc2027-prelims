#include<bits/stdc++.h>
using namespace std;
using ll=long long;
struct P{ll x,y;};
struct V{ll x,y;};
V add(const P&a,const P&b){return {a.x-b.x,a.y-b.y};}
bool operator <(const V&a,const V&b){return (a.x==b.x?a.y<b.y:a.x<b.x);}
bool operator ==(const V&a,const V&b){return a.x==b.x&&a.y==b.y;}
ll C(const V&a,const V&b){return a.x*b.y-b.x*a.y;}
bool check(const P&p1,const P&p2,const P&p3,const P&q1,const P&q2,const P&q3)
{
	V a[3]={add(p2,p1),add(p3,p2),add(p1,p3)},b[3]={add(q2,q1),add(q3,q2),add(q1,q3)};
	sort(a,a+3);
	sort(b,b+3);
	for(int i=0;i<3;i++) if(!(a[i]==b[i])) return 0;
	V e1=add(p2,p1),e2=add(p3,p2),d=add(q1,p1);
	ll D=C(e1,e2),cx=C(d,e2),cy=C(e1,d);
	if(cx%D||cy%D) return 0;
	ll x=cx/D,y=cy/D,s=((x+y)%3+3)%3;
	return !s;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		P p1,p2,p3,q1,q2,q3; 
		cin>>p1.x>>p1.y>>p2.x>>p2.y>>p3.x>>p3.y>>q1.x>>q1.y>>q2.x>>q2.y>>q3.x>>q3.y;
		cout<<(check(p1,p2,p3,q1,q2,q3)?"YES":"NO")<<"\n";
	}
	return 0;
}