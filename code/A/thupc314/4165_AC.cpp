#include <bits/stdc++.h>

using namespace std;

int main()
{
	int T;
	cin>>T;
	while(T--)
	{
		string s,t;
		int i,x[26]={0};
		cin>>s>>t;
		for(auto c:s)x[c-'a']^=1;
		for(auto c:t)x[c-'a']^=1;
		bool ans=0;
		for(i=0;i<26;++i)
			ans|=x[i];
		putchar("10"[ans]);
	}
	return 0;
}