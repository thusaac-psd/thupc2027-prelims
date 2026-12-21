#include<bits/stdc++.h>
using namespace std;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0); 
	int t;
	cin>>t;
	while(t--)
	{
		string a,b;
		cin>>a>>b;
		if((a.size()&1)!=(b.size()&1))
		{
			cout<<0;
			continue;
		}
		map<char,int>mpa,mpb;
		for(auto x:a)
		{
			mpa[x]++;
		}
		for(auto x:b)
		{
			mpb[x]++;
		}
		bool ok=1;
		for(auto& [x,y]:mpa)
		{
			if(mpb.count(x)==0&&(y&1)||mpb.count(x)&&(mpb[x]&1)!=(y&1))
			{
				ok=0;
				break;
			}
		}
		if(ok)
		{
			for(auto& [x,y]:mpb)
			{
				if(mpa.count(x)==0&&(y&1)||mpa.count(x)&&(mpa[x]&1)!=(y&1))
				{
					ok=0;
					break;
				}
			}
		}
		cout<<ok;
	}
	return 0;
}