#include<bits/stdc++.h>
using namespace std;
int T,s[27];
int main()
{
	cin>>T;
	while(T--)
	{
		string a,b;
		cin>>a>>b;
        for(int i=0;i<26;i++)s[i]=0;
		for(char c:a)s[c-'a']++;
		for(char c:b)s[c-'a']++;
		bool flag=true;
		for(int i=0;i<26;i++)flag&=(s[i]%2==0);
		cout<<flag;
	}
	return 0;
}