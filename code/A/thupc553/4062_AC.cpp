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
int cnt1[26],cnt2[26];
string sa,sb;
signed main()
{
	int T=read();
	while(T--)
	{
		cin>>sa>>sb;
		for(auto i:sa)
		{
			cnt1[i-'a']++;
		}
		for(auto i:sb)
		{
			cnt2[i-'a']++;
		}
		int ans=1;
		for(int i=0;i<26;i++)
		{
			if((cnt1[i]&1)!=(cnt2[i]&1))
			{
				ans=0;
				break;
			}
		}
		write(ans);
		for(int i=0;i<26;i++)
		{
			cnt1[i]=cnt2[i]=0;
		}
	}
	return 0;
}