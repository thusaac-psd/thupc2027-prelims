#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int long long
struct node
{
	int x,y;
}a[10],b[10],c[10];
int ans=1;
node sub(node s,node t)
{
	return {s.x-t.x,s.y-t.y};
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
void run()
{
	ans=1;
	for(int i=1;i<=3;i++)cin>>a[i].x>>a[i].y;
	for(int i=1;i<=3;i++)cin>>b[i].x>>b[i].y;
	if(equal(sub(b[1],b[2]),sub(a[1],a[2]))||equal(sub(b[1],b[2]),sub(a[2],a[3]))||equal(sub(b[1],b[2]),sub(a[3],a[1])));
	else ans=0;
	if(equal(sub(b[1],b[3]),sub(a[1],a[3]))||equal(sub(b[1],b[3]),sub(a[3],a[2]))||equal(sub(b[1],b[3]),sub(a[2],a[1])));
	else ans=0;
	if(equal(sub(b[2],b[3]),sub(a[2],a[3]))||equal(sub(b[2],b[3]),sub(a[3],a[1]))||equal(sub(b[2],b[3]),sub(a[1],a[2])));
	else ans=0;
	a[2]=sub(a[2],a[1]); 
	a[3]=sub(a[3],a[1]);
	c[1]=get(sub(b[1],a[1]),a[2],a[3]);
	if((c[1].x+c[1].y)&1)ans=0;
	cout<<(ans?"Yes\n":"No\n"); 
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(NULL);cout.tie(NULL);
	int t;
	cin>>t;
	while(t--)run();
	return 0; 
}
/*
1
0 0 2 0 0 2
0 0 0 2 2 0
*/ 