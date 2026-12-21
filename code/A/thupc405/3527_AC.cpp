#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

string str,str2;
ll ch[30],ch2[30];

signed main()
{
	ll n;
	scanf("%lld",&n);
	for(int i=1;i<=n;i++)
	{
		cin>>str>>str2;
		memset(ch,0,sizeof ch);
		memset(ch2,0,sizeof ch2);
		for(int j=0;j<str.length();j++)
			ch[str[j]-'a']++;
		for(int j=0;j<str2.length();j++)
			ch2[str2[j]-'a']++;
		bool flag=false;
		for(int i=0;i<30;i++)
		if(ch[i]%2!=ch2[i]%2) 
		{
			printf("0");
			flag=true;
			break;
		}
		if(!flag) printf("1");
	 } 
	 printf("\n");
	 return 0; 	
}