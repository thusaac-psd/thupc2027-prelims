#include<bits/stdc++.h>
#define ll long long
#define ld long double
#define INF 0x3f3f3f3f
using namespace std;
inline int read()
{
    int x = 0,f = 1;
    char ch = getchar();
    while(ch < '0' || ch > '9'){if(ch == '-') f = -1; ch = getchar();}
    while(ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + ch - 48,ch = getchar();
    return x * f;
}
struct node{
	ll x,y;
}p1,p2,p3,q1,q2,q3;
node add(node A,node B)
{
	return {A.x + B.x,A.y + B.y};
}
node rev(node A)
{
	return {-A.x,-A.y};
}
bool checkshape(node p1,node p2,node p3,node q1,node q2,node q3)
{
	return (p1.x - p2.x == q1.x - q2.x && p1.y - p2.y == q1.y - q2.y && p1.x - p3.x == q1.x - q3.x && p1.y - p3.y == q1.y - q3.y);
}
bool checkshape2(node p1,node p2,node p3,node q1,node q2,node q3)
{
	return (p1.x - p2.x == q2.x - q1.x && p1.y - p2.y == q2.y - q1.y && p1.x - p3.x == q3.x - q1.x && p1.y - p3.y == q3.y - q1.y);
}
node checkachieve(node p2,node p3,node q)
{
	ll tmpb = q.x * p2.y - q.y * p2.x;
	ll tb = p3.x * p2.y - p2.x * p3.y;
	if(tmpb % tb) return {INF,INF};
	ll b = tmpb / tb;
	ll tmpa = q.x - b * p3.x;
	ll ta = p2.x;
	if(ta == 0) tmpa = q.y - b * p3.y,ta = p2.y;
	if(tmpa % ta) return {INF,INF};
	return {tmpa / ta,b};
}
bool same(node A,node B)
{
	return A.x == B.x && A.y == B.y;
}
void solve()
{
	scanf("%lld%lld%lld%lld%lld%lld",&p1.x,&p1.y,&p2.x,&p2.y,&p3.x,&p3.y);
	scanf("%lld%lld%lld%lld%lld%lld",&q1.x,&q1.y,&q2.x,&q2.y,&q3.x,&q3.y);
	p2 = add(p2,rev(p1));
	p3 = add(p3,rev(p1));
	q1 = add(q1,rev(p1));
	q2 = add(q2,rev(p1));
	q3 = add(q3,rev(p1));
	node tmp = checkachieve(add(p2,p3),add(add(p3,p3),rev(p2)),q1);
	if(same(tmp,{INF,INF}))
	{
		printf("No\n");
		return;
	}
	bool f2 = (same(q2,add(q1,p2)) || same(q2,add(q1,rev(p3))) || same(q2,add(q1,add(p3,rev(p2)))) );
	bool f3 = (same(q3,add(q1,p3)) || same(q3,add(q1,rev(p2))) || same(q3,add(q1,add(p2,rev(p3)))) );
	if(f2 && f3) printf("Yes\n");
	else printf("No\n");
}
int main()
{
	ll T;
	scanf("%lld",&T);
	while(T--) solve();
	return 0;
}