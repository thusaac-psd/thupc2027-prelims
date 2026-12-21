#include<bits/stdc++.h>
using namespace std;
const int N=5;
int T;
struct nd
{
	long long x,y;
}p[N],q[N];
nd pp[N];
bool check(int p1,int p2,int p3)
{
	pp[1]=p[p1];pp[2]=p[p2];pp[3]=p[p3];
//	printf("%d %d %d %d %d %d\n",pp[1].x,pp[1].y,pp[2].x,pp[2].y,pp[3].x,pp[3].y);
	for(int i=2;i<=3;i++)
	{
		if(pp[i].x-pp[1].x!=q[i].x-q[1].x) return false;
		if(pp[i].y-pp[1].y!=q[i].y-q[1].y) return false;
	}
	long long delx=q[1].x-pp[1].x,dely=q[1].y-pp[1].y;
//	printf("%lld %lld\n",delx,dely);
	nd l1=(nd){pp[2].x-pp[1].x,pp[2].y-pp[1].y};
	nd l2=(nd){pp[3].x-pp[1].x,pp[3].y-pp[1].y};
	if((l1.y*delx-l1.x*dely)%(l2.x*l1.y-l1.x*l2.y)!=0) return false;
	if((l2.y*delx-l2.x*dely)%(l2.x*l1.y-l1.x*l2.y)!=0) return false;
	return true;
}
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		for(int i=1;i<=3;i++) scanf("%lld%lld",&p[i].x,&p[i].y);
		for(int i=1;i<=3;i++) scanf("%lld%lld",&q[i].x,&q[i].y);
		if(check(1,2,3)||check(2,3,1)||check(3,1,2)) printf("YES\n");
		else
		{
			p[3].x=(p[1].x+p[2].x-p[3].x);
			p[3].y=(p[1].y+p[2].y-p[3].y);
			if(check(1,2,3)||check(2,3,1)||check(3,1,2)) printf("YES\n");
			else printf("NO\n");
		}
	}
}