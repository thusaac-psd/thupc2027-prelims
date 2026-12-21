#include<iostream>
using namespace std;
int T;
string s,t,e;
int mps[30],mpt[30];
int main()
{
	cin>>T;
	while(T--)
	{
		cin>>s>>t;
		for(int i=0;i<26;i++) mps[i]=mpt[i]=0;
		for(int i=0;i<s.size();i++) mps[s[i]-'a']++;
		for(int i=0;i<t.size();i++) mpt[t[i]-'a']++;
		for(int i=0;i<26;i++) mps[i]%=2,mpt[i]%=2;
		bool ok=true;
		for(int i=0;i<26;i++)
		{
			if(mps[i]!=mpt[i]) ok=false;
		}
		if(ok) e+='1';
		else e+='0';
	}
	cout<<e<<"\n";
	return 0;
}