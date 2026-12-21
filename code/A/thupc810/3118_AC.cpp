#include<bits/stdc++.h>
using namespace std;
long long t,i,c[200],d;
string a,b;
int main()
{
	cin>>t;
	while(t--)
	{
		cin>>a>>b;d=1;
		for(i=0;i<a.size();i=i+1)c[a[i]-97]++;
		for(i=0;i<b.size();i=i+1)c[b[i]-97]++;
		for(i=0;i<=25;i=i+1)
		{
			if(c[i]%2)d=0;
			c[i]=0;
		}
		cout<<d;
	}
	return 0;
}