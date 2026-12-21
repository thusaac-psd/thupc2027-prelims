#include <bits/stdc++.h>
using namespace std;
int main()
{
	int T;
	cin>>T;
	while(T--)
	{
		string s,t;
		cin>>s>>t;
		vector<int>S(33,0),T(33,0);
		for(int i=0;i<s.size();i++)S[s[i]-'a']^=1;
		for(int i=0;i<t.size();i++)T[t[i]-'a']^=1;
		bool f=1;
		for(int i=0;i<33;i++)
		{
			if(S[i]!=T[i])
			{
				f=0;
				break;
			}
		}
		if(f)cout<<"1";
		else cout<<"0";
	}
	return 0;
}