#include<iostream>
using namespace std;
int T;
string A,B;
int cntA[28],cntB[28];
string ans;
signed main()
{
	cin>>T;
	while(T--)
	{
		cin>>A>>B;
		for(int i=0;i<(int)A.size();i++)
		{
			cntA[A[i]-'a']++;
		}
		for(int i=0;i<(int)B.size();i++)
		{
			cntB[B[i]-'a']++;
		}
		bool flag=1;
		for(int i=0;i<26;i++)
		{
			if(cntA[i]%2!=cntB[i]%2) flag=0;
		}
		if(flag) ans+='1';
		else ans+='0';
		for(int i=0;i<26;i++) cntA[i]=cntB[i]=0;
	}
	cout<<ans;
	return 0;
}