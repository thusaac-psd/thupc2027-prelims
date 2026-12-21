#include<bits/stdc++.h>
using namespace std;
int t,sx[30],sy[30],n,m;
string x,y;
int main()
{
	cin.tie(0)->sync_with_stdio(0);
	cin>>t;
	while(t--)
	{
		cin>>x>>y;
		n=x.size();m=y.size();
		for(int i=0;i<n;i++) sx[x[i]-'a']++;
		for(int i=0;i<m;i++) sy[y[i]-'a']++;
		bool f=1;
		for(int i=0;i<26;i++)
		{
			int s=abs(sx[i]-sy[i]);
			if(s&1) f=0;
			sx[i]=sy[i]=0;
		}
		int s=abs(n-m);
		if(s&1) f=0;
		cout<<f;
	}
	return 0;
}