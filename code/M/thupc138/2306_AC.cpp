#include<bits/stdc++.h>
using namespace std;
int read()
{
	int x=0,fl=1;
	char c=getchar();
	while (c!='-'&&(c<'0'||c>'9')) c=getchar();
	if (c=='-')
	{
		fl=-1;
		c=getchar();
	}
	while (c>='0'&&c<='9')
	{
		x=x*10+c-'0';
		c=getchar();
	}
	return x*fl;
}
int main()
{
	cout<<"Mirror";
	return 0;
}