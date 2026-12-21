#include<bits/stdc++.h>
using namespace std;
const long long jz[6][2][2]=
{
	{
		{1,0},
		{0,1}
	},
	{
		{0,-1},
		{-1,0}
	},
	{
		{-1,0},
		{1,1}
	},
	{
		{1,1},
		{0,-1}
	},
	{
		{-1,-1},
		{1,0}
	},
	{
		{0,1},
		{-1,-1}
	}
};
struct node{
	long long x,y;
};
long long T;
inline __int128 det(__int128 ax,__int128 ay,__int128 bx,__int128 by){
	return ax*by-ay*bx;
}
int main(){

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin>>T;
	while(T--)
	{
		node p[3],q[3];
		long long i;
		for(i=0;i<3;i++)
		{
			cin>>p[i].x>>p[i].y;
		}
		for(i=0;i<3;i++)
		{
			cin>>q[i].x>>q[i].y;
		}
		__int128 ux=p[1].x-p[0].x;
		__int128 uy=p[1].y-p[0].y;
		__int128 vx=p[2].x-p[0].x;
		__int128 vy=p[2].y-p[0].y;
		__int128 d=det(ux,uy,vx,vy);
		__int128 w[3][2];
		for(i=0;i<3;i++)
		{
			__int128 dx=q[i].x-p[0].x;
			__int128 dy=q[i].y-p[0].y;
			w[i][0]=det(dx,dy,vx,vy);
			w[i][1]=det(ux,uy,dx,dy);
		}
		bool flag=true;
		if(w[0][0]%d!=0||w[0][1]%d!=0)
		{
			flag=false;
		}
		else
		{
			__int128 a=w[0][0]/d;
			__int128 b=w[0][1]/d;
			if((a-b)%3!=0)
			{
				flag=false;
			}
		}
		if(flag)
		{
			__int128 d2[2]={w[1][0]-w[0][0],w[1][1]-w[0][1]};
			__int128 d3[2]={w[2][0]-w[0][0],w[2][1]-w[0][1]};
			bool fd=false;
			for(i=0;i<6;i++)
			{
				if(d2[0]==d*jz[i][0][0]&&d2[1]==d*jz[i][1][0]&&d3[0]==d*jz[i][0][1]&&d3[1]==d*jz[i][1][1])
				{
					fd=true;
					break;
				}
			}
			flag=fd;
		}
		if(flag)
		{
			cout<<"Yes\n";
		}
		else
		{
			cout<<"No\n";
		}
	}

	return 0;
}
