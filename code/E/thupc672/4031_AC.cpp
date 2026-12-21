#include<bits/stdc++.h>
using namespace std;
int main()
{
	int n;
	scanf("%d",&n);
	int m=(n+1)/2;
	printf("%d\n",m);
	for(int i=1;i<=m;i++)
	{
		printf("%d %d\n",i,i+m-1);
	}
	string s;
	cin >> s;
	int L=1;
	for(int i=0;i<m;i++)
	{
		if(s[i]=='0') L=i+1+m;
		else break;
	}
	if(L>1)
	{
		printf("%d\n",L);
		return 0;
	}
	int R=m;
	for(int i=m-1;i>=0;i--)
	{
		if(s[i]=='0') R=i;
		else break;
	}
	printf("%d\n",R);
	return 0;
}