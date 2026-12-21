#include<bits/stdc++.h>
using namespace std;
char s[1000011];
char c[1000011];
int a[111],b[111];
int main()
{
	int t;
	scanf("%d",&t);
	for(int i=1;i<=t;i++)
	{
		for(int i=1;i<=30;i++)a[i]=0,b[i]=0;
		scanf("%s",s+1);
		scanf("%s",c+1);
		int n=strlen(s+1);
		for(int i=1;i<=n;i++)a[s[i]-'a'+1]=a[s[i]-'a'+1]^1;
		int m=strlen(c+1);
		for(int i=1;i<=m;i++)b[c[i]-'a'+1]=b[c[i]-'a'+1]^1;
		bool c=false;
		for(int i=1;i<=26;i++)
		{
			if(a[i]!=b[i])
			{
				c=true;break;
			}
		}
		if(c==false)printf("1");
		else printf("0");
	}
	printf("\n");
}