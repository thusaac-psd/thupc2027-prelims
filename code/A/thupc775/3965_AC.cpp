#include<bits/stdc++.h>
using namespace std;
int main()
{
	int T;
	cin>>T;
	string t;
	while(T--)
	{
		string s1,s2;
		cin>>s1;
		cin>>s2;
		int x1[30]={};
		int x2[30]={};
		int i;
		for(i=0;i<(int)s1.size();i++)
		{
			x1[s1[i]-'a']++;
		}
		for(i=0;i<(int)s2.size();i++)
		{
			x2[s2[i]-'a']++;
		}
		int count=1;
		if(s1.size()%2!=s2.size()%2)
		{
			count=0;
		}
		for(i=0;i<26;i++)
		{
			if(x1[i]%2!=x2[i]%2&&(x1[i]!=0||x2[i]!=0))
			{
				count=0;
			}
//			cout<<x1[i]<<" "<<x2[i]<<endl;
		}
		if(count==1)
		{
			t+='1';
		}
		else
		{
			t+='0';
		}
	}
	cout<<t<<endl;
	return 0;
}