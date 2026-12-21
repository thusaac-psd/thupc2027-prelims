#include<bits/stdc++.h>
#ifdef __linux__
#define getchar getchar_unlocked
#define putchar putchar_unlocked
#endif
#ifndef ll
#define int long long
#endif
#define code using
#define by namespace
#define plh std
code by plh;
namespace fastio
{
	inline int read()
	{
		int z=0,f=1;
		char c=getchar();
		if(c==EOF)
		{
			exit(0);
		}
		while(c<'0'||c>'9')
		{
			if(c==EOF)
			{
				exit(0);
			}
			if(c=='-')
			{
				f=-1;
			}
			c=getchar();
		}
		while(c>='0'&&c<='9')
		{
			z=z*10+c-'0';
			c=getchar();
		}
		return z*f;
	}
	inline void read(int *st,int *ed)
	{
		for(;st!=ed;st++)
		{
			(*st)=read();
		}
	}
	inline void write(int x)
	{
		if(x<0)
		{
			putchar('-');
			x=-x;
		}
		static int top=0,stk[106];
		while(x)
		{
			stk[++top]=x%10;
			x/=10;
		}
		if(!top)
		{
			stk[++top]=0;
		}
		while(top)
		{
			putchar(char(stk[top--]+'0'));
		}
	}
	inline void write(string s)
	{
		for(auto i:s)
		{
			putchar(i);
		}
	}
	template<typename T>inline void write(vector<T>v,char c)
	{
		for(auto i:v)
		{
			write(i);
			putchar(c);
		}
	}
	inline void write(int *st,int *ed,char c)
	{
		for(;st!=ed;st++)
		{
			write(*st);
			putchar(c);
		}
	}
}
inline int MOD(int x,int mod)
{
	if(x>=mod||-x>=mod)
	{
		x%=mod;
	}
	if(x<0)
	{
		x+=mod;
	}
	return x;
}
using namespace fastio;
struct point{
	int x,y;
}tr1[6],tr2[6];
struct vec{
	int x,y;
}p[6],q[6];
vec operator - (vec a,vec b)
{
	a.x-=b.x,a.y-=b.y;
	return a;
}
vec operator * (vec a,int b)
{
	a.x*=b,a.y*=b;
	return a;
}
int operator * (const vec &a,const vec &b)
{
	return a.x*b.x+a.y*b.y;
}
bool operator == (const vec &a,const vec &b)
{
	if(a.x==b.x&&a.y==b.y)
	{
		return true;
	}
	return false;
}
bool check()
{
	for(int i=1;i<=3;i++)
	{
		p[i].x=tr2[i].x-tr1[i].x;
		p[i].y=tr2[i].y-tr1[i].y;
	}
	bool fl=true;
	for(int i=1;i<=3;i++)
	{
		for(int j=i+1;j<=3;j++)
		{
			if(!p[i].x&&!p[i].y)
			{
				if(p[j].x||p[j].y)
				{
					fl=false;
					break;
				}
			}
			else
			{
				if(!(p[i]==p[j]))
				{
					fl=false;
					break;
				}
			}
		}
		if(!fl)
		{
			break;
		}
	}
	if(!fl)
	{
		return false;
	}
	if(!p[1].x&&!p[1].y)
	{
		return true;
	}
	for(int i=1;i<=3;i++)
	{
		q[i].x=tr1[i].x-tr1[i%3+1].x;
		q[i].y=tr1[i].y-tr1[i%3+1].y;
	}
	for(int i=1;i<=3;i++)
	{
		int x=i,y=(i+1)%3+1;
		if(p[i].x*q[x].y-p[i].y*q[x].x&&!(q[y].x*q[x].y-q[y].y*q[x].x))
		{
			return false;
		}
		if((p[i].x*q[x].y-p[i].y*q[x].x)%(q[y].x*q[x].y-q[y].y*q[x].x))
		{
			return false;
		}
		int mu=(p[i].x*q[x].y-p[i].y*q[x].x)/(q[y].x*q[x].y-q[y].y*q[x].x);
		vec d=p[i]-(q[y]*mu);
		if(!q[x].x&&d.x||!q[x].y&&d.y)
		{
			return false;
		}
		if(q[x].x&&d.x%q[x].x)
		{
			return false;
		}
		if(q[x].y&&d.y%q[x].y)
		{
			return false;
		}
		int lam=(q[x].x?d.x/q[x].x:d.y/q[x].y);
		if((lam+mu)%3)
		{
			return false;
		}
	}
	return true;
}
signed main()
{
	int T=read();
	while(T--)
	{
		for(int i=1;i<=3;i++)
		{
			tr1[i]=(point){read(),read()};
		}
		for(int i=1;i<=3;i++)
		{
			tr2[i]=(point){read(),read()};
		}
		string ans="No";
		if(check())
		{
			ans="Yes";
		}
		tr1[1].x=tr1[2].x+tr1[3].x-tr1[1].x,tr1[1].y=tr1[2].y+tr1[3].y-tr1[1].y;
		if(check())
		{
			ans="Yes";
		}
		tr1[1].x=tr1[2].x+tr1[3].x-tr1[1].x,tr1[1].y=tr1[2].y+tr1[3].y-tr1[1].y;
		tr1[2].x=tr1[1].x+tr1[3].x-tr1[2].x,tr1[2].y=tr1[1].y+tr1[3].y-tr1[2].y;
		if(check())
		{
			ans="Yes";
		}
		tr1[2].x=tr1[1].x+tr1[3].x-tr1[2].x,tr1[2].y=tr1[1].y+tr1[3].y-tr1[2].y;
		tr1[3].x=tr1[1].x+tr1[2].x-tr1[3].x,tr1[3].y=tr1[1].y+tr1[2].y-tr1[3].y;
		if(check())
		{
			ans="Yes";
		}
		tr1[2].x=tr1[1].x+tr1[3].x-tr1[2].x,tr1[2].y=tr1[1].y+tr1[3].y-tr1[2].y;
		if(check())
		{
			ans="Yes";
		}
		tr1[2].x=tr1[1].x+tr1[3].x-tr1[2].x,tr1[2].y=tr1[1].y+tr1[3].y-tr1[2].y;
		tr1[1].x=tr1[2].x+tr1[3].x-tr1[1].x,tr1[1].y=tr1[2].y+tr1[3].y-tr1[1].y;
		if(check())
		{
			ans="Yes";
		}
		write(ans);
		putchar('\n');
	}
	return 0;
}