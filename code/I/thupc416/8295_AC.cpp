#include<bits/stdc++.h>
using namespace std;
#define ll __int128
int T;
struct Vec{
	ll x,y;
	Vec operator +(const Vec &b)const{
		return Vec{x+b.x,y+b.y};
	}
	Vec operator -(const Vec &b)const{
		return Vec{x-b.x,y-b.y};
	}
	bool operator ==(const Vec &b)const{
		return x==b.x&&y==b.y;
	}
};
struct Triangle{
	Vec A,B,C;
}Tri[15],Tar;
Triangle change(Triangle Tri,int op)
{
	if(op==1)
	{
		Tri.A=Tri.B+Tri.C-Tri.A;
	}
	else if(op==2)
	{
		Tri.B=Tri.A+Tri.C-Tri.B;
	}
	else
	{
		Tri.C=Tri.A+Tri.B-Tri.C;
	}
	return Tri;
}
ll read()
{
	ll ans=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0')
	{
		if(c=='-')
			f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		ans=ans*10+c-48;
		c=getchar();
	}
	return ans*f;
}
int main()
{
	cin>>T;
	while(T--)
	{
		Tri[0].A.x=read(),Tri[0].A.y=read(),Tri[0].B.x=read(),Tri[0].B.y=read(),Tri[0].C.x=read(),Tri[0].C.y=read();
		Tar.A.x=read(),Tar.A.y=read(),Tar.B.x=read(),Tar.B.y=read(),Tar.C.x=read(),Tar.C.y=read();
		Tri[1]=change(Tri[0],1);
		Tri[2]=change(Tri[0],2);
		Tri[3]=change(Tri[0],3);
		Tri[4]=change(Tri[1],3);
		Tri[5]=change(Tri[3],1);
		Vec dir1=Tri[0].B+Tri[0].C-Tri[0].A-Tri[0].A;
		Vec dir2=Tri[0].A+Tri[0].C-Tri[0].B-Tri[0].B;
		//cout<<dir1.x<<" "<<dir1.y<<"|"<<dir2.x<<" "<<dir2.y<<"\n";
		//Vec dir3=Tri[0].B+Tri[0].A-Tri[0].C;
		bool flag=false;
		for(int i=0;i<=5;i++)
		{
			//cout<<i<<"\n";
			Vec d1=Tar.A-Tri[i].A,d2=Tar.B-Tri[i].B,d3=Tar.C-Tri[i].C;
			//cout<<d1.x<<" "<<d1.y<<"|"<<d2.x<<" "<<d2.y<<"|"<<d3.x<<" "<<d3.y<<"\n";
			if(d1==d2&&d2==d3)
			{
				if(dir1.x==0)
				{
					if(d1.x%dir2.x!=0)
						continue;
					ll B=d1.x/dir2.x;
					if((d1.y-B*dir2.y)%dir1.y!=0)
						continue;
					else
					{
						flag=true;
						break;
					}
				}
				ll rhs=d1.y*dir1.x-d1.x*dir1.y,lhs=dir1.x*dir2.y-dir1.y*dir2.x;
				//cout<<rhs<<" "<<lhs<<"\n";
				if(lhs==0&&rhs!=0)
					continue;
				if(lhs!=0&&rhs%lhs!=0)
					continue;
				ll B=rhs/lhs;
				//cout<<"!"<<B<<endl;
				if((d1.x-B*dir2.x)%dir1.x==0)
				{
					flag=true;
					break;
				}
			}
		}
		if(flag)
			puts("Yes");
		else
			puts("No");
	}
	return 0;
 }

