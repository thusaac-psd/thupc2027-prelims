#include<bits/stdc++.h>
using namespace std;
int main()
{
	ios_base::sync_with_stdio(false);
	int T;
	cin>>T;
	while(T--)
	{
		string s,t;
		cin>>s>>t;
		vector<int> a(233);
		for(auto ch:s)
		{
			a[ch]^=1;
		}
		for(auto ch:t)
		{
			a[ch]^=1;
		}
		int ok=1;
		for(int i='a';i<='z';i++)
		{
			if(a[i])
				ok=0;
		}
		if(ok)cout<<1;
		else cout<<0;
	}
	return 0;
}