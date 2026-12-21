#include<bits/stdc++.h>
using namespace std;
int a1[30],b1[30];
int main()
{
	int T;
	cin>>T;
	while(T--)
	{
		memset(a1,0,sizeof(a1));
		memset(b1,0,sizeof(b1));
		string a,b;
		cin>>a>>b;
		for(int i=0;i<int(a.size());i++)
		{
			a1[a[i]-'a'+1]++;
		}
		for(int i=0;i<int(b.size());i++)
		{
			b1[b[i]-'a'+1]++;
		}
		int ok=1;
		for(int i=1;i<=26;i++)
		{
			if(a1[i]%2!=b1[i]%2)ok=0;
		}
		cout<<ok;
	}
	return 0;
 } 