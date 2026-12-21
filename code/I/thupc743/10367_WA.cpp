#include<bits/stdc++.h>
#define int long long
#define ull unsigned long long
#define i128 __int128
#define ls x<<1
#define rs x<<1|1
#define f(x,y,z) for(int x=y;x<=z;x++)
#define g(x,y,z) for(int x=y;x>=z;x--)
using namespace std;
const int N=2e5+5;
int t,n,m;
struct node{int x,y,z;}c[N],d[N];
bool mo(i128 x,i128 y)
{
	if(!y)
	{
		if(!x)return 1;
		return 0;
	}
	if(!(x%y))return 1;
	return 0;
}
i128 mu(i128 x,i128 y)
{
	if(!y)return 0;
	return x/y;
}
i128 ab(i128 x)
{
	if(x>=0)return x;
	return -x;
}
bool cmp(node x,node y)
{
	if(x.x!=y.x)return x.x<y.x;
	return x.y<y.y;
}
bool cmp1(node x,node y)
{
	if(x.x!=y.x)return x.x>y.x;
		return x.y>y.y;
}
signed main()
{
	//ios::sync_with_stdio(0);
	//cin.tie(0);
	//cout.tie(0);
	cin>>t;
	while(t--)
	{
		int a[7],b[7];
		f(i,1,6)cin>>a[i]>>b[i];
		/*f(k,1,3)
		{
			flag=1;
			swap(a[1],a[2]),swap(b[1],b[2]),swap(a[1],a[3]),swap(b[1],b[3]);
			//f(i,1,6)cout<<a[i]<<" "<<b[i]<<'\n';
			//cout<<'\n';
			f(i,1,3)
			{
				int j=(i%3)+1;
				if(a[i]-a[j]+a[7-i]-a[7-j]!=0)flag=0;
				if(b[i]-b[j]+b[7-i]-b[7-j]!=0)flag=0;
			}
			if(flag)
			{
				a[1]=a[2]+a[3]-a[1],b[1]=b[2]+b[3]-b[1];
			}
		}
		f(i,1,6)cout<<a[i]<<" "<<b[i]<<'\n';*/
		bool bo=1;
		f(i,1,3)c[i]={a[i],b[i],i};
		f(i,1,3)d[i]={a[i+3],b[i+3],i+3};
		sort(c+1,c+4,cmp1);
		sort(d+1,d+4,cmp);
		int r;
		bool flag=1;
		f(i,1,3)
		{
			if(c[i].x+d[i].x!=c[1].x+d[1].x)flag=0;
			if(c[i].y+d[i].y!=c[1].y+d[1].y)flag=0;
		}
		if(flag)
		{
			c[1].x=c[2].x+c[3].x-c[1].x;
			c[1].y=c[2].y+c[3].y-c[1].y;
		}
		sort(c+1,c+4,cmp);
		f(i,1,3)
		{
			if(c[i].x-d[i].x!=c[1].x-d[1].x)bo=0;
			if(c[i].y-d[i].y!=c[1].y-d[1].y)bo=0;
		}
		if(abs(c[1].z-c[2].z-d[1].z+d[2].z)%3!=0)
		{
			c[1].x=c[2].x+c[3].x-c[1].x;
			c[1].y=c[2].y+c[3].y-c[1].y;
			c[2].x=c[1].x+c[3].x-c[2].x;
			c[2].y=c[1].y+c[3].y-c[2].y;
		}
		sort(c+1,c+4,cmp);
		f(i,1,3)a[c[i].z]=c[i].x,b[c[i].z]=c[i].y;
		f(i,1,3)a[d[i].z]=d[i].x,b[d[i].z]=d[i].y;
		f(i,1,3)if(c[i].z==1)r=d[i].z;
		//f(i,1,6)cout<<a[i]<<" "<<b[i]<<'\n';
		//cout<<r<<'\n';
		if(bo)
		{
			int p[3],q[3];
			f(i,1,2)p[i]=a[i+1]-a[i],q[i]=b[i+1]-b[i];
			//cout<<"?"<<'\n';
			//f(i,1,2)cout<<p[i]<<" "<<q[i]<<'\n';
			//cout<<"!"<<'\n';
			if(mo(ab((a[r]-a[1])*q[1]-(b[r]-b[1])*p[1]),ab(p[2]*q[1]-p[1]*q[2])))
			{
				i128 y=mu(((a[r]-a[1])*q[1]-(b[r]-b[1])*p[1]),(p[2]*q[1]-p[1]*q[2]));
				if(mo(ab((a[r]-a[1])*q[1]-y*p[2]*q[1]),ab(p[1]*q[1])))
				{
					if(mo(ab((a[r]-a[1])*q[1]-y*p[2]*q[1]),ab(p[1]*q[1])))
					{
						i128 z;
						if(p[1])z=mu(((a[r]-a[1])-y*p[2]),(p[1]));
						else z=mu((b[r]-b[1]-y*q[2]),q[1]);
						//cout<<y<<" "<<z<<" "<<y+z+a[1]-a[r]<<'\n';
						if(ab(y+z+1-r)%3==0)
						{
							cout<<"Yes"<<'\n';
							continue;
						}
					}
				}
			}
			cout<<"No"<<'\n';
			continue;
		}
		if(!bo)cout<<"No"<<'\n';
	}
	return 0;
}