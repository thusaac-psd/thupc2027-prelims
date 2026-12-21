#include<bits/stdc++.h>
using namespace std;
void read(long long &x)
{
	x=0;
	int w=1;
	char ch=getchar();
	while(ch<'0' or ch>'9')
	{
		if(ch=='-') w=-1;
		ch=getchar();
	}
	while(ch>='0' and ch<='9')
	{
		x=(x<<3)+(x<<1)+ch-48;
		ch=getchar();
	}
	x*=w;
}
void write(long long x)
{
	if(x<0){putchar('-');x=-x;}
	int sta[100],top=0;
	do
	{
		sta[top++]=x%10;
		x/=10;
	}while(x);
	while(top--) putchar(sta[top]+48);
	putchar('\n');
}
int main()
{
	printf("Mirror");
	return 0;
}