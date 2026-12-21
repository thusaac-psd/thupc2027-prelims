#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,num,tmp[210],tmp2[210],flg=0;
char s[2000100],a[1000010],b[1000010];
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--)
	{
		cin>>a>>b;
		num=0;
		flg=0;
		memset(tmp,0,sizeof(tmp));
		memset(tmp2,0,sizeof(tmp2));
		for(int i=0;a[i];i++)
		{
			tmp[(int)(a[i])]++;
		}
		for(int i=0;b[i];i++)
		{
			tmp2[(int)(b[i])]++;
		}
		for(int i=97;i<=122;i++)
		{
			if(tmp[i]%2!=tmp2[i]%2)
			{
				flg=1;
			}
		}
		if(!flg)
		{
			cout<<1;
		}
		else
		{
			cout<<0;
		}
	}
	return 0;
} 