#include<bits/stdc++.h>
using namespace std;
struct dot
{
	long long x,y;
};
int T;
long long w1,w2;
bool flag;
dot a1,a2,a3,b1,b2,b3,s1,s2;
int main()
{
	cin>>T;
	while(T--)
	{
		cin>>a1.x>>a1.y>>a2.x>>a2.y>>a3.x>>a3.y>>b1.x>>b1.y>>b2.x>>b2.y>>b3.x>>b3.y;
		s1.x=a2.x+a3.x-2*a1.x;
		s1.y=a2.y+a3.y-2*a1.y;
		s2.x=3*a3.x-3*a1.x;
		s2.y=3*a3.y-3*a1.y;
		if(!(s1.x*s2.y-s1.y*s2.x)||!(s2.x*s1.y-s2.y*s1.x)||((b1.x-a1.x)*s2.y-(b1.y-a1.y)*s2.x)%(s1.x*s2.y-s1.y*s2.x)||((b1.x-a1.x)*s1.y-(b1.y-a1.y)*s1.x)%(s2.x*s1.y-s2.y*s1.x))
		{
			cout<<"No\n";
			continue;
		}
		else
		{
			a2.x+=b1.x-a1.x;
			a2.y+=b1.y-a1.y;
			a3.x+=b1.x-a1.x;
			a3.y+=b1.y-a1.y;
			a1.x=b1.x;
			a1.y=b1.y;
			flag=0;
			for(int i=0;i<=5;i++)
			{
				if(a2.x==b2.x&&a2.y==b2.y&&a3.x==b3.x&&a3.y==b3.y)
				{
					cout<<"Yes\n";
					flag=1;
					break;
				}
				if(i&1)
				{
					a2.x=a1.x+a3.x-a2.x;
					a2.y=a1.y+a3.y-a2.y;
				}
				else
				{
					a3.x=a1.x+a2.x-a3.x;
					a3.y=a1.y+a2.y-a3.y;
				}
			}
			if(!flag)
			{
				cout<<"No\n";
			}
		}
	}
	return 0;
}