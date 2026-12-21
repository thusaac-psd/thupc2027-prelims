#include<bits/stdc++.h>
using namespace std;
int main()
{
	int t;
	cin>>t;
	while(t--)
	{
		string a,b;
		cin>>a>>b;
		int c=a.size()-b.size();
		if(abs(c)%2!=0)
		{
			cout<<"0";
		}
		else
		{
			vector<int>aa(30,0);
			vector<int>bb(30,0);
			for(int i=0;i<a.size();i++)
			{
				aa[a[i]-'a']++;
			}
			for(int i=0;i<b.size();i++)
			{
				bb[b[i]-'a']++;
			}
			int flag=0;
			for(int i=0;i<=25;i++)
			{
				if(abs(aa[i]-bb[i])%2!=0) flag=1;
			}
			if(flag==0) cout<<"1";
			else cout<<"0";
		}
	}
}
/*
10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a
1101011100*/