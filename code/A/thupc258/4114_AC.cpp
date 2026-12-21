#include <bits/stdc++.h>
using namespace std;
int t,ta[101],tb[101];
char a[1000001],b[1000001];
int main()
{
	scanf("%d",&t);
	while(t--)
	   {
	   	scanf("%s%s",a+1,b+1);
	   	int n=strlen(a+1),m=strlen(b+1);
	   	memset(ta,0,sizeof(ta)),memset(tb,0,sizeof(tb));
	   	for(int i=1;i<=n;i++)ta[a[i]-'a']++;
	   	for(int i=1;i<=m;i++)tb[b[i]-'a']++;
	   	int fl=1;
	   	for(int i=0;i<26;i++)
	   		if((ta[i]&1)!=(tb[i]&1))fl=0;
	   	printf("%d",fl);
	   }
	return 0;
}