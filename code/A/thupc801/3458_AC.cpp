#include<bits/stdc++.h>
using namespace std;

int main() 
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		string a,b;
		cin>>a>>b;
		vector<int>cnta(26,0),cntb(26,0);
		for(int i=0;i<a.size();i++)
		{
			cnta[a[i]-'a']^=1;
		}
		for(int i=0;i<b.size();i++)
		{
			cntb[b[i]-'a']^=1;
		}
		if (cnta==cntb) 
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