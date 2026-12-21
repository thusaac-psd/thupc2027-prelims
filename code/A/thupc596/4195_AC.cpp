#include<bits/stdc++.h>
using namespace std;

inline int read();

int T;
string a,b; 
int t[27];

int main()
{
	T=read();
	while(T--)
	{
		cin>>a>>b;
		for(int i=0;i<26;++i)
		{
			t[i]=0;
		}
		if((a.size()&1)!=(b.size()&1))
		{
			cout<<"0";
		}
		else
		{
			for(int i=0;i<a.size();++i)
			{
				t[a[i]-'a']--;
			}
			for(int i=0;i<b.size();++i)
			{
				t[b[i]-'a']++;
			}
			int f=1;
			for(int i=0;i<26;++i)
			{
				if(t[i]&1)
				{
					f=0;
					break;
				}
			}
			cout<<f;
		}
	}
	return 0;
}

inline int read()
{
	int x=0,f=1;
	char c=getchar();
	while(!isdigit(c))
	{
		if(c=='-')
		{
			f=-1;
		}
		c=getchar();
	}
	while(isdigit(c))
	{
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*f;
}
