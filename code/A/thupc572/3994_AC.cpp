#include<bits/stdc++.h>
using namespace std;
const int N=1000010;

int n,l1,l2;
char ch1[N],ch2[N]; 
int a[30],b[30];

int main()
{
	scanf("%d",&n);
	while (n--)
	{
		memset(a,0,sizeof a);
		memset(b,0,sizeof b);
		scanf("%s",ch1+1);
		scanf("%s",ch2+1);
		l1=strlen(ch1+1);
		l2=strlen(ch2+1);
		for (int i=1;i<=l1;i++)
		{
			a[ch1[i]-'a']^=1;
		}
		for (int i=1;i<=l2;i++)
		{
			b[ch2[i]-'a']^=1;
		}
		bool bo=1;
		for (int i=0;i<26;i++)
		{
			if (a[i]!=b[i])
			{
				bo=0;
				break;
			}
		}
		if (bo) printf("1");
		else printf("0");
	}
	return 0;
}