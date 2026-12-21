#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int t;
struct node
{
	ll x,y;
}p[4],q[4];
ll ax,ay;
ll bx,by;
ll Ax,Ay;
ll Bx,By;
bool f;
bool ok(ll a,ll b,ll c,ll d)
{
	if (Ax==a&&Ay==b&&Bx==c&&By==d) return 1;
	return 0;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>t;
	while(t--)
	{
		f=0;
		for (int i=1;i<=3;i++) cin>>p[i].x>>p[i].y;
		for (int i=1;i<=3;i++) cin>>q[i].x>>q[i].y;
		ax=p[2].x-p[1].x;
		ay=p[2].y-p[1].y;
		bx=p[3].x-p[1].x;
		by=p[3].y-p[1].y;
		Ax=q[2].x-q[1].x;
		Ay=q[2].y-q[1].y;
		Bx=q[3].x-q[1].x;
		By=q[3].y-q[1].y;
		if (ok(ax,ay,bx,by)) f=1;
		else if (ok(-bx,-by,-ax,-ay)) f=1;
		else if (ok(bx-ax,by-ay,bx,by)) f=1;
		else if (ok(ax,ay,ax-bx,ay-by)) f=1;
		else if (ok(-bx,-by,ax-bx,ay-by)) f=1;
		else if (ok(bx-ax,by-ay,-ax,-ay)) f=1;
		if (!f)
		{
			cout<<"NO\n";
			continue;
		}
		ll mod=ax*by-ay*bx;
		bool f1=1;
		for (int i=1;i<=3;i++)
		{
			ll vx=q[i].x-p[1].x;
			ll vy=q[i].y-p[1].y;
			if ((vx*by-vy*bx)%mod!=0||(ax*vy-ay*vx)%mod!=0)
			{
				f1=0;
				break;
			}
			ll X=(vx*by-vy*bx)/mod;
			ll Y=(ax*vy-ay*vx)/mod;
			ll res=((X-Y)%3+3)%3;
			if (res!=i-1)
			{
				f1=0;
				break;
			}
		}
		if (f1) cout<<"YES\n";
		else cout<<"NO\n";
	}
	return 0;
}