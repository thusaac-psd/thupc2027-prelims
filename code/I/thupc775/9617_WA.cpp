#include<bits/stdc++.h>
using namespace std;
struct me{
	long long a1,a2,b1,b2,c1,c2;;
}t[4];
int main()
{
	int T;
	cin>>T;
	while(T--)
	{
		long long t1,t2;
		long long x1,x2,x3;
		long long y1,y2,y3;
		long long dx[2]={};
		long long dy[2]={};
		cin>>x1>>y1;
		cin>>x2>>y2;
		cin>>x3>>y3;
		//第一个
		t[0].a1=x1;
		t[0].a2=y1;
		t[0].b1=x2;
		t[0].b2=y2;
		t[0].c1=x3;
		t[0].c2=y3;
		//第二个，第一个关于两个的对称
		t1=x2+x3-x1;
		t2=y2+y3-y1;
		t[1].a1=t1;
		t[1].a2=t2;
		t[1].b1=x2;
		t[1].b2=y2;
		t[1].c1=x3;
		t[1].c2=y3;
		//第三给，第二个关于两个的对称
		t1=x1+x3-x2;
		t2=y1+y3-y2;
		dx[0]=t1-x1;
		dy[0]=t2-y1;
		t[2].a1=x1;
		t[2].a2=y1;
		t[2].b1=t1;
		t[2].b2=t2;
		t[2].c1=x3;
		t[2].c2=y3;
		//第四个，第三个关于两个的对称
		t1=x1+x2-x3;
		t2=y1+y2-y3;
		dx[1]=t1-x1;
		dy[1]=t2-y1;
		t[3].a1=x1;
		t[3].a2=y1;
		t[3].b1=x2;
		t[3].b2=y2;
		t[3].c1=t1;
		t[3].c2=t2;
		
		long long c;
//		cout<<dx[0]<<" "<<dx[1]<<" "<<dy[0]<<" "<<dy[1]<<endl;
		cin>>x1>>y1>>x2>>y2>>x3>>y3;
		int q=0;
		long long x;
		long long y;
		//验证图形平移是否到达
		int count=0;
		for(int i=0;i<4;i++)
		{
			
//			cout<<t[i].a1<<" "<<t[i].a2<<" "<<t[i].b1<<" "<<t[i].b2<<" "<<t[i].c1<<" "<<t[i].c2<<endl;
			long long m=x1-t[i].a1;
			long long h=y1-t[i].a2;
			if(m==x2-t[i].b1&&m==x3-t[i].c1&&h==y2-t[i].b2&&h==y3-t[i].c2)
			{
				count=1;
				x=t[i].a1;
				y=t[i].a2;
			}
		}
		//单点平移
		long long m=(x-x1)*dy[0]-(y-y1)*dx[0];
		long long n=(dy[0]*dx[1]-dx[0]*dy[1]);
		if(n==0)
		{
			c=0;
			if((x-x1-dx[1]*c)%dx[0]==0)
			{
				q=1;
			}
		}
		else 
		{
			c=m/n;
			if(((x-x1)-dx[1]*c)%dx[0]==0)
			{
				q=1;
			}
		}
		int i,j;
		int ct=0;
		int xp[3]={x1,x2,x3};
		int yp[3]={y1,y2,y3};
		int xq[3]={t[0].a1,t[1].b1,t[1].c1};
		int yq[3]={t[0].a2,t[1].b2,t[1].c2};
		int cp=0;
		for(i=0;i<3;i++)
		{
			for(j=0;j<3;j++)
			{
				if(xp[i]==xq[j]&&yp[i]==yq[j]&&i!=j)
				{
					cp=1;
				}
			}
		}
		if(count==1&&q==1&&cp==0)
		{
			cout<<"YES"<<endl;
		}
		else
		{
			cout<<"NO"<<endl;
		}//		
	}
	return 0;
}