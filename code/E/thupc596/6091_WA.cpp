#include<bits/stdc++.h>
using namespace std;

inline int read();

int n;

int main()
{
	n=read();
	int m=(n+1)/2;
	cout<<m<<"\n";
	for(int i=1;i<=m;++i)
	{
		cout<<i+1<<" "<<i+m-(n&1)<<"\n";
	}
	string s;
	cin>>s;
	int cnt=0; 
	for(int i=0;i<s.size();++i)
	{
		if(s[i]=='1')
		{
			cnt++;
		}
	}
	cout<<(s[0]=='1'?cnt+1:n-cnt+1);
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
