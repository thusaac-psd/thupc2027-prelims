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
signed main()
{
	//ios::sync_with_stdio(0);
	//cin.tie(0);
	//cout.tie(0);
	cin>>t;
	while(t--)
	{
		int x[7],y[7];
		f(i,1,6)cin>>x[i]>>y[i];
		i128 a[7],b[7];
		f(i,1,3)
		{
			int j=i%3+1;
			a[i]=x[i]+x[j];
			b[i]=y[i]+y[j];
			a[i+3]=x[i+3]+x[j+3];
			b[i+3]=y[i+3]+y[j+3];
		}
		bool flag=1;
		f(k,1,3)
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
				f(i,1,2)a[i]=2*a[3]-a[i],b[i]=2*b[3]-b[i];
				swap(a[1],a[2]),swap(b[1],b[2]);
			}
		}
		//f(i,1,6)cout<<a[i]<<" "<<b[i]<<'\n';
		bool bo=0;
		f(k,1,3)
		{
			flag=1;
			swap(a[1],a[2]),swap(b[1],b[2]),swap(a[1],a[3]),swap(b[1],b[3]);
			f(i,1,3)
			{
				int j=(i%3)+1;
				if(a[i]-a[j]!=a[i+3]-a[j+3])flag=0;
				if(b[i]-b[j]!=b[i+3]-b[j+3])flag=0;
			}
			if(flag)
			{
				bo=1;
				i128 p[3],q[3];
				f(i,1,2)p[i]=2*(a[i]-a[i+1]),q[i]=2*(b[i]-b[i+1]);
				//cout<<"?"<<'\n';
				//f(i,1,2)cout<<p[i]<<" "<<q[i]<<'\n';
				//cout<<"!"<<'\n';
				if(mo(ab((a[4]-a[1])*q[1]-(b[4]-b[1])*p[1]),ab(p[2]*q[1]-p[1]*q[2])))
				{
					i128 y=mu(((a[4]-a[1])*q[1]-(b[4]-b[1])*p[1]),(p[2]*q[1]-p[1]*q[2]));
					if(mo(ab((a[4]-a[1])*q[1]-y*p[2]*q[1]),ab(p[1]*q[1])))
					{
						if(mo(ab((a[4]-a[1])*q[1]-y*p[2]*q[1]),ab(p[1]*q[1])))
						{
							i128 z;
							if(p[1])z=mu(((a[4]-a[1])-y*p[2]),(p[1]));
							else z=mu((b[4]-b[1]-y*q[2]),q[1]);
							//cout<<k<<" "<<y<<" "<<z<<'\n';
							if(ab(y+z-k)%3==0)
							{
								cout<<"Yes"<<'\n';
								continue;
							}
						}
					}
				}
				cout<<"No"<<'\n';
				break;
			}
		}
		if(!bo)cout<<"No"<<'\n';
	}
	return 0;
}