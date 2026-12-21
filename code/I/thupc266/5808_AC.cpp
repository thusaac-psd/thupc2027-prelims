#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int __int128 
struct node
{
	int x,y;
}a[10],b[10],c[10];
int ans=1;
node sub(node s,node t)
{
	return {s.x-t.x,s.y-t.y};
}
node add(node s,node t)
{
	return {s.x+t.x,s.y+t.y};
}
bool equal(node s,node t)
{
	return (s.x==t.x)&&(s.y==t.y);
}
node get(node p,node s,node t)
{
	node res;
	int r1=p.x*s.y-p.y*s.x,r2=t.x*s.y-s.x*t.y;
	if(r1%r2)ans=0;
	else res.y=r1/r2;
	r1=p.x*t.y-p.y*t.x,r2=s.x*t.y-s.y*t.x;
	if(r1%r2)ans=0;
	else res.x=r1/r2;
	return res; 
}
void in(int &g)
{
	long long x;
	cin>>x;
	g=x;
}
void run()
{
	ans=1;
	for(int i=1;i<=3;i++)in(a[i].x),in(a[i].y);
	for(int i=1;i<=3;i++)in(b[i].x),in(b[i].y);
	if(equal(sub(b[1],b[2]),sub(a[1],a[2]))||equal(sub(b[1],b[2]),sub(a[2],a[3]))||equal(sub(b[1],b[2]),sub(a[3],a[1])));
	else ans=0;
	if(equal(sub(b[1],b[3]),sub(a[1],a[3]))||equal(sub(b[1],b[3]),sub(a[3],a[2]))||equal(sub(b[1],b[3]),sub(a[2],a[1])));
	else ans=0;
	if(equal(sub(b[2],b[3]),sub(a[2],a[3]))||equal(sub(b[2],b[3]),sub(a[3],a[1]))||equal(sub(b[2],b[3]),sub(a[1],a[2])));
	else ans=0;
	node p,q; 
	p=sub(add(a[2],a[3]),add(a[1],a[1])); 
	q=sub(add(a[3],a[1]),add(a[2],a[2]));
	c[1]=get(sub(b[1],a[1]),p,q);
	cout<<(ans?"Yes\n":"No\n");
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(NULL);cout.tie(NULL);
	int t;
	in(t);
	while(t--)run();
	return 0; 
}
/*
1
0 0 2 0 1 1
-1 1 1 1 0 0
*/ 