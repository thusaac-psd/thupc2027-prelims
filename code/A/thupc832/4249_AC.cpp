#include <bits/stdc++.h>
using namespace std;
long long l1,l2,T,f;
string s1,s2;
map <char,long long> m1,m2;
int main()
{
 	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>s1>>s2;
		l1=s1.length();
		l2=s2.length();
		if(abs(l1-l2)%2==1)
		{
			cout<<"0";
			continue;
		}
		m1.clear();
		m2.clear();
		for (int i=0;i<s1.length();i++)
		{
			m1[s1[i]]++;
		}
		for (int i=0;i<s2.length();i++)
		{
			m2[s2[i]]++;
		}
		f=1;
		for (int i=0;i<s1.length();i++)
		{
			if(abs(m1[s1[i]]-m2[s1[i]])%2!=0)
			{
				f=-1;
				break;
			}
		}
		for (int i=0;i<s2.length();i++)
		{
			if(abs(m1[s2[i]]-m2[s2[i]])%2!=0)
			{
				f=-1;
				break;
			}
		}
		if(f==1)
		{
			cout<<"1";
		}
		else
		{
			cout<<"0";
		}
	}
	return 0;
}