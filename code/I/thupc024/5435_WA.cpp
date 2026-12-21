#include<bits/stdc++.h>
#define ll long long
#define ld long double
#define INF 0x7f7f7f7f7f7f7f7f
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
bool checkachieve(node pa,node pb,node q)
{
	ll tmpb = q.x * pa.y - q.y * pa.x;
	ll tb = pb.x * pa.y - pa.x * pb.y;
	if(tmpb % tb) return 0;
	ll b = tmpb / tb;
	ll tmpa = q.x - b * pb.x;
	ll ta = pa.x;
	if(ta == 0) tmpa = q.y - b * pb.y,ta = pa.y;
	if(tmpa % ta) return 0;
	return 1;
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
	bool g = checkachieve(add(p2,p3),add(add(p3,p3),rev(p2)),q1);
	if(!g)
	{
		printf("No\n");
		return;
	}
	bool f = 0;
	f |= (same(q2,add(q1,p2)) && same(q3,add(q1,p3)) );
	f |= (same(q2,add(q1,p2)) && same(q3,add(q1,add(p2,rev(p3)))) );
	f |= (same(q2,add(q1,rev(p3)) ) && same(q3,add(q1,add(p2,rev(p3)))) );
	f |= (same(q2,add(q1,rev(p3)) ) && same(q3,add(q1,rev(p2))) );
	f |= (same(q2,add(q1,add(p3,rev(p2)))) && same(q3,add(q1,p3)) );
	f |= (same(q2,add(q1,add(p3,rev(p2)))) && same(q3,add(q1,rev(p2))) );
	if(f) printf("Yes\n");
	else printf("No\n");
}
int main()
{
	ll T;
	scanf("%lld",&T);
	while(T--) solve();
	return 0;
}